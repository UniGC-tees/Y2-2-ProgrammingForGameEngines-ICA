// Fill out your copyright notice in the Description page of Project Settings.


#include "AC_Inventory.h"

#include "InputTriggers.h"
#include "PhysicalItem.h"
#include "GameFramework/PlayerInput.h"

#define slotIsUsed Inventory.Find(slotKey) != nullptr
#define slotIsEmpty Inventory.Find(slotKey) == nullptr

#define grabbedIsUsed Inventory.Find(-1) != nullptr
#define grabbedIsEmpty Inventory.Find(-1) == nullptr

#define slotAndGrabIdDoNotMatch Inventory.Find(slotKey)->id != Inventory.Find(-1)->id
#define grabIsUnstackable Inventory.Find(-1)->id == -1

// Sets default values for this component's properties
UAC_Inventory::UAC_Inventory()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

bool UAC_Inventory::AttemptToAddItem(FSillyItem item)
{
	if (Inventory.Num() < max)
	{
		int lowest = FindLowestUsableSlotKey(Inventory, -1, item.id);
		
		if (Inventory.Contains(lowest))		Inventory.Find(lowest)->Stack += item.Stack;
		else 								Inventory.Add(lowest, item);
		
		OnPickup.Broadcast(lowest);
		return true;
	}
	else // could be an item that can stack into a slot, check inv for any item matching ids
	{
		if (item.id != -1)
		{
			//check
			
			int lowest = FindLowestUsableSlotKey(Inventory, -1, item.id);
			
			if (Inventory.Contains(lowest))
			{
				Inventory.Find(lowest)->Stack += item.Stack;
				
				OnPickup.Broadcast(lowest);
				return true;
			}
			else
			{
				OnRejected.Broadcast();
				return false;
			}
		}
		else
		{
			OnRejected.Broadcast();
			return false;
		}
	}
}

int UAC_Inventory::FindLowestEmptySlotKey(TMap<int, FSillyItem> inv, int startingFrom)
{
	while (inv.Contains(startingFrom))
	{
		startingFrom++;
	}
	return startingFrom;
}

int UAC_Inventory::FindLowestUsableSlotKey(TMap<int, FSillyItem> inv, int startingFrom, int itemID)
{
	if (itemID != -1)
	{
		for (int i = startingFrom; i < max; i++)
    	{
    		if (inv.Contains(i))
    		{
    			if (itemID == Inventory.Find(i)->id)
    			{
    				return i;
    			}
    		}
    	}
	}
	return FindLowestEmptySlotKey(inv, 0);
}

// dropped == true
bool UAC_Inventory::DropItem(int slotKey)
{
	
	if (Inventory.IsEmpty()) return false;
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	FVector Location(GetOwner()->GetRootComponent()->GetForwardVector() * dropDistance + GetOwner()->GetActorLocation());
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FActorSpawnParameters SpawnInfo;
	
	APhysicalItem* newItem = GetWorld()->SpawnActor<APhysicalItem>(Location,Rotation,SpawnInfo);
	
	newItem->itemData = *Inventory.Find(slotKey);
	
	newItem->OnConstruction(FTransform());
	
	Inventory.Remove(slotKey);
	
	return true;
}

bool UAC_Inventory::TryGrab(int slotKey)
{
	if (Inventory.Find(-1) != nullptr) return false;
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	FSillyItem item = *Inventory.Find(slotKey);
	
	Inventory.Add(-1, item);
	Inventory.Remove(slotKey);
	
	OnGrabbed.Broadcast();
	
	return true;
}

bool UAC_Inventory::TryGrabOne(int slotKey)
{
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	if (Inventory.Find(-1) == nullptr) // hand is empty, slot is holding smtg
	{
		auto temp = *Inventory.Find(slotKey);
		temp.Stack = 1;
		
		Inventory.Add(-1, temp);
		
		Inventory.Find(slotKey)->Stack--;
		if (Inventory.Find(slotKey)->Stack <= 0) Inventory.Remove(slotKey);
		
		OnGrabbed.Broadcast();
		return true;
	}
	else //hand and slot r holding smtg
	{
		if (Inventory.Find(slotKey)->id == -1) return false;
		
		if (Inventory.Find(slotKey)->id != Inventory.Find(-1)->id) return false;
		else //they r the same
		{
			Inventory.Find(-1)->Stack++;
			Inventory.Find(slotKey)->Stack--;
			if (Inventory.Find(slotKey)->Stack <= 0) Inventory.Remove(slotKey);
			
			OnGrabbed.Broadcast();
			return true;
		}
	}
}

bool UAC_Inventory::TryPlace(int slotKey)
{
	if (Inventory.Find(-1) == nullptr) return false;
	FSillyItem grabItemCopy = *Inventory.Find(-1);
	
	if (Inventory.Find(slotKey) != nullptr)
	{
		FSillyItem slotItemCopy = *Inventory.Find(slotKey);
		if (grabItemCopy.id == slotItemCopy.id and grabItemCopy.id != -1)
		{
			Inventory.Find(slotKey)->Stack += grabItemCopy.Stack;
			Inventory.Remove(-1);
			
			OnPlaced.Broadcast(slotKey);
			
			return true;
		}
		else return false;
	}
	
	Inventory.Add(slotKey, grabItemCopy);
	Inventory.Remove(-1);	
	
	OnPlaced.Broadcast(slotKey);
	
	return true;
}

bool UAC_Inventory::TryPlaceOne(int slotKey)
{
	// if this lit ever runs we r placing 1 into a blank slot #lazy #woke #hi
	if (Inventory.Find(-1) == nullptr) return false;
	
	auto temp = *Inventory.Find(-1);
	temp.Stack = 1;
	
	Inventory.Add(slotKey, temp);
	Inventory.Find(-1)->Stack--;
	
	if (Inventory.Find(-1)->Stack <= 0) Inventory.Remove(-1);
	
	OnPlaced.Broadcast(slotKey);
	
	return true;	
}

bool UAC_Inventory::TrySwap(int slotKey)
{
	if (Inventory.Find(-1) == nullptr) return false;
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	FSillyItem temp = *Inventory.Find(-1);
	
	Inventory.Add(-1, *Inventory.Find(slotKey));
	Inventory.Add(slotKey, temp);
	
	OnPlaced.Broadcast(slotKey);
	OnGrabbed.Broadcast();
	
	return true;
}

bool UAC_Inventory::IsGrabbingItem()
{
	if (Inventory.Find(-1) == nullptr)	return false;
	else									return true;
}

void UAC_Inventory::Sort()
{
	/*if (Inventory.IsEmpty()) return;
	
	TArray<int> EmptySlots;
	
	TMap<int/* id #1#, int/* slot #1#> earliestItemPositions;
	
	for (int currentSlotKey = 0; currentSlotKey < max; currentSlotKey++)
	{
		FSillyItem* currentSlot = Inventory.Find(currentSlotKey);
		
		if (currentSlot == nullptr)
		{
			EmptySlots.Add(currentSlotKey);
			continue;
		}
		
		if (currentSlot->id != -1)
		{
			if (earliestItemPositions.Find(currentSlot->id));
				
				
				
				// make func for moving something to a stack so this gets easier
				// 
		}
	}*/
}

void UAC_Inventory::SortDifferent()
{
	for (int i = 0; i < max; ++i)
	{
		if (Inventory.Find(i) != nullptr)
		{
			auto itemCopy = *Inventory.Find(i);
			
			Inventory.Remove(i);
			
			Inventory.Add(-1, itemCopy);
			TryPlace(FindLowestUsableSlotKey(Inventory,0,itemCopy.id));
		}
	}
	UpdateWidgetAll();
}

void UAC_Inventory::Scramble()
{
	// go thru all slots and add all full slots to array
	TArray<FSillyItem> tempUsedSlotToItemArray;

	for (int i = 0; i < max; ++i)
	{
		if (Inventory.Find(i) != nullptr) tempUsedSlotToItemArray.Add(*Inventory.Find(i));
	}
	
	// clear inv
	EmptyInvNotGrabbed();
	
	// make array of slotkeys from 0 to max
	
	TArray<int> tempEmptySlots;
	
	for (int i = 0; i < max; ++i)
	{
		tempEmptySlots.Add(i);
	}
	
	// go thru first array and add them to the inv and remove each one while also removing that as a possible slot to get from the second one
	for (auto dawg : tempUsedSlotToItemArray)
	{
		int rand = FMath::RandRange(0, tempEmptySlots.Num() - 1);
		Inventory.Add(tempEmptySlots[rand], dawg);
		tempEmptySlots.RemoveAt(rand);
	}
	
	UpdateWidgetAll();
}

void UAC_Inventory::UpdateWidgetAll()
{
	for (int i = -1; i < max; ++i)
	{
		UpdateSlot.Broadcast(i);
	}
}

EGrabPlaceMaybe UAC_Inventory::TrySomething(int slotKey)
{	
	if (IsGrabbingItem())
	{
		if ((slotIsUsed and slotAndGrabIdDoNotMatch) or (slotIsUsed and grabIsUnstackable))
		{
			if (TrySwap(slotKey)) return Swapped;
			else return Failed;
		}
		else
		{
			if (TryPlace(slotKey)) return Placed;
			else return Failed;	
		}
	}
	else
	{
		if (TryGrab(slotKey)) return Grabbed;
		else return Failed;
	}
}

EGrabPlaceMaybe UAC_Inventory::TryGrabOrPlaceOne(int slotKey)
{
	if (IsGrabbingItem())
	{
		if (Inventory.Find(slotKey) != nullptr)
		{
			if (TryGrabOne(slotKey)) return Grabbed;
		}
		else
		{
			if (TryPlaceOne(slotKey)) return Placed;
			else return Failed;
		}
	}
	else
	{
		if (TryGrabOne(slotKey)) return Grabbed;
		else return Failed;
	}
	return Failed;
}

void UAC_Inventory::Bin(int slotKey)
{
	Inventory.Remove(slotKey);
}

void UAC_Inventory::EmptyInvNotGrabbed()
{
	if (grabbedIsUsed)
	{
		auto grabbedCopy = *Inventory.Find(-1);
		Inventory.Empty();
		Inventory.Add(-1, grabbedCopy);
	}
	else
	{
		Inventory.Empty();
	}
}


// Called when the game starts
void UAC_Inventory::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAC_Inventory::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

