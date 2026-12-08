// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Components/ActorComponent.h"
#include "FSillyItem.h"
#include "AC_Inventory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPickupSignature, int, slotKey);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUpdateSlotSignature, int, slotKey);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRejectedSignature);

/**
 * 
 */
USTRUCT(Blueprintable)
struct FSillyItem
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FString Name = TEXT("UNSET NAME");
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int id = -1;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int Stack = 1;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UStaticMesh> Mesh;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UTexture> Icon;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGrabbedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlacedSignature, int, slotKey);

UENUM(Blueprintable)
enum EGrabPlaceMaybe
{
	Grabbed,
	Placed,
	Swapped,
	Failed
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LABWEEK2_API UAC_Inventory : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAC_Inventory();
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory")
	TMap<int, FSillyItem> Inventory;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory")
	int max = 60;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory", meta=(ClampMin=0, ClampMax=1000))
	int dropDistance = 150;
	
	UFUNCTION(BlueprintCallable)
	bool AttemptToAddItem(FSillyItem item);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	int FindLowestEmptySlotKey(TMap<int, FSillyItem> inv, int startingFrom);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	int FindLowestUsableSlotKey(TMap<int, FSillyItem> inv, int startingFrom, int itemID);
	
	UFUNCTION(BlueprintCallable)
	bool DropItem(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	bool TryGrab(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	bool TryGrabOne(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	bool TryPlace(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	bool TryPlaceOne(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	bool TrySwap(int slotKey);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	bool IsGrabbingItem();
	
	UFUNCTION(BlueprintCallable)
	void Sort();
	
	UFUNCTION(BlueprintCallable)
	void SortDifferent();
	
	UFUNCTION(BlueprintCallable)
	void Scramble();
	
	UFUNCTION(BlueprintCallable)
	void UpdateWidgetAll();
	
	UFUNCTION(BlueprintCallable)
	EGrabPlaceMaybe TrySomething(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	EGrabPlaceMaybe TryGrabOrPlaceOne(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	void Bin(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	void EmptyInvNotGrabbed();
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnPickupSignature OnPickup;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnRejectedSignature OnRejected;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnGrabbedSignature OnGrabbed;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnPlacedSignature OnPlaced;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FUpdateSlotSignature UpdateSlot;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
