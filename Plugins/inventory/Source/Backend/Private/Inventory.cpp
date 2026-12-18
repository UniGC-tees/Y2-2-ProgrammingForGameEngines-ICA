// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory.h"
#include "WorldItem.h"

#define slotIsUsed Inventory.Find(slotKey) != nullptr
#define slotIsEmpty Inventory.Find(slotKey) == nullptr

#define grabbedIsUsed Inventory.Find(-1) != nullptr
#define grabbedIsEmpty Inventory.Find(-1) == nullptr

#define slotAndGrabIdDoNotMatch Inventory.Find(slotKey)->id != Inventory.Find(-1)->id
#define grabIsUnstackable Inventory.Find(-1)->id == -1

// Sets default values for this component's properties
UInventory::UInventory()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

bool UInventory::AttemptToAddItem(FDataItem item)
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

int UInventory::FindLowestEmptySlotKey(TMap<int, FDataItem> inv, int startingFrom)
{
	while (inv.Contains(startingFrom))
	{
		startingFrom++;
	}
	return startingFrom;
}

int UInventory::FindLowestUsableSlotKey(TMap<int, FDataItem> inv, int startingFrom, int itemID)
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
bool UInventory::DropItem(int slotKey)
{
	if (Inventory.IsEmpty()) return false;
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	FVector Location(GetOwner()->GetRootComponent()->GetForwardVector() * dropDistance + GetOwner()->GetActorLocation());
	FActorSpawnParameters SpawnInfo;
	
	FTransform dawg;
	dawg.SetLocation(Location);
	
	AWorldItem* newItem = GetWorld()->SpawnActorDeferred<AWorldItem>(AWorldItem::StaticClass(),dawg);
	
	newItem->itemData = *Inventory.Find(slotKey);
	
	Inventory.Remove(slotKey);
	
	newItem->FinishSpawning(dawg);
	
	return true;
}

bool UInventory::TryGrab(int slotKey)
{
	if (Inventory.Find(-1) != nullptr) return false;
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	FDataItem item = *Inventory.Find(slotKey);
	
	Inventory.Add(-1, item);
	Inventory.Remove(slotKey);
	
	OnGrabbed.Broadcast();
	
	return true;
}

bool UInventory::TryGrabOne(int slotKey)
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

bool UInventory::TryPlace(int slotKey)
{
	if (Inventory.Find(-1) == nullptr) return false;
	FDataItem grabItemCopy = *Inventory.Find(-1);
	
	if (Inventory.Find(slotKey) != nullptr)
	{
		FDataItem slotItemCopy = *Inventory.Find(slotKey);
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

bool UInventory::TryPlaceOne(int slotKey)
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

bool UInventory::TrySwap(int slotKey)
{
	if (Inventory.Find(-1) == nullptr) return false;
	if (Inventory.Find(slotKey) == nullptr) return false;
	
	FDataItem temp = *Inventory.Find(-1);
	
	Inventory.Add(-1, *Inventory.Find(slotKey));
	Inventory.Add(slotKey, temp);
	
	OnPlaced.Broadcast(slotKey);
	OnGrabbed.Broadcast();
	
	return true;
}

bool UInventory::IsGrabbingItem()
{
	if (Inventory.Find(-1) == nullptr)	return false;
	else									return true;
}

void UInventory::SillySort()
{
	if (Inventory.IsEmpty()) return;
	
	TArray<FDataItem> stackables;
	TArray<FDataItem> nonStackables;
	TArray<int> validKeys;
	Inventory.GetKeys(validKeys);
	
	// iterate thru inv and keep track of all of the stuff we have seen
	for (auto key : validKeys)
	{
		FDataItem* currentSlot = Inventory.Find(key);
		if (currentSlot == nullptr) continue; // should not be needed as they are all valid keys
		
		if (currentSlot->id != -1)
		{ // stackable item slot
			StackOrAddIntoItemDataArray(&stackables, *currentSlot);
		}
		
		if (currentSlot->id == -1)
		{ // non stackable item slot
			nonStackables.Add(*currentSlot);
		}
	} // gone thru everything
	
	Inventory.Reset();
	
	// fill inv with the stuff
	for (int i = 0; i < stackables.Num(); i++)
	{
		Inventory.Add(Inventory.Num(), stackables[i]);
	}
	
	for (int i = 0; i < nonStackables.Num(); i++)
	{
		Inventory.Add(Inventory.Num(), nonStackables[i]);
	}
	
	UpdateWidgetAll();
	// done????? maybe?????
}

void UInventory::SortDifferent() //just a more simple sort that uses some preexisting fuctions (not as good tho)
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

void UInventory::Scramble()
{
	// go thru all slots and add all full slots to array
	TArray<FDataItem> tempUsedSlotToItemArray;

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

void UInventory::UpdateWidgetAll()
{
	for (int i = -1; i < max; ++i)
	{
		UpdateSlot.Broadcast(i);
	}
}

ESlotAction UInventory::TrySomething(int slotKey)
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

ESlotAction UInventory::TryGrabOrPlaceOne(int slotKey)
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

void UInventory::Bin(int slotKey)
{
	Inventory.Remove(slotKey);
}

void UInventory::EmptyInvNotGrabbed()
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

void UInventory::StackOrAddIntoItemDataArray(TArray<FDataItem>* itemDataArray, FDataItem item)
{
	
	if (itemDataArray == nullptr) return;
	
	for (int i = 0; i < itemDataArray->Num(); i++)
	{
		// try find and add
		if ((*itemDataArray)[i].id == item.id)
		{ // found
			(*itemDataArray)[i].Stack += item.Stack; // add to existing stack
			return;
		}
	} // could not be found and added
	itemDataArray->Add(item); // add in new stack section
}


// Called when the game starts
void UInventory::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInventory::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

