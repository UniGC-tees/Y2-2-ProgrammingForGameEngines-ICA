// Fill out your copyright notice in the Description page of Project Settings.


#include "AC_Inventory.h"

#include "InputTriggers.h"
#include "PhysicalItem.h"
#include "GameFramework/PlayerInput.h"

// Sets default values for this component's properties
UAC_Inventory::UAC_Inventory()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

FSillyItem UAC_Inventory::GetInvState()
{
	return FSillyItem {TEXT("rock"),67};
}

bool UAC_Inventory::AttemptToAddItem(FSillyItem item)
{
	if (Inventory.Num() < max)
	{
		Inventory.Add(item);
		return true;
	}
	else return false;
}

// dropped == true
bool UAC_Inventory::DropItem(int index)
{
	
	if (Inventory.IsEmpty()) return false;
	
	FVector Location(GetOwner()->GetRootComponent()->GetForwardVector() * dropDistance + GetOwner()->GetActorLocation());
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FActorSpawnParameters SpawnInfo;
	
	APhysicalItem* newItem = GetWorld()->SpawnActor<APhysicalItem>(Location,Rotation,SpawnInfo);
	newItem->itemData = Inventory[index];
	newItem->OnConstruction(FTransform());
	
	Inventory.RemoveAt(index);
	
	return true;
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

