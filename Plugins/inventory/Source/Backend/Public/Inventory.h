// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Components/ActorComponent.h"
#include "Inventory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPickupSignature, int, slotKey);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUpdateSlotSignature, int, slotKey);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRejectedSignature);

/**
 * 
 */
USTRUCT(Blueprintable)
struct BACKEND_API FDataItem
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
enum ESlotAction
{
	Grabbed,
	Placed,
	Swapped,
	Failed
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BACKEND_API UInventory : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UInventory();
	
	void StackOrAddIntoItemDataArray(TArray<FDataItem>* itemDataArray, FDataItem* item);
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory")
	TMap<int, FDataItem> Inventory;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory")
	int max = 60;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory", meta=(UIMin=0, UIMax=1000))
	int dropDistance = 150;
	
	UFUNCTION(BlueprintCallable)
	bool AttemptToAddItem(FDataItem item);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	int FindLowestEmptySlotKey(TMap<int, FDataItem> inv, int startingFrom);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	int FindLowestUsableSlotKey(TMap<int, FDataItem> inv, int startingFrom, int itemID);
	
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
	void SillySort();
	
	UFUNCTION(BlueprintCallable)
	void SortDifferent();
	
	UFUNCTION(BlueprintCallable)
	void Scramble();
	
	UFUNCTION(BlueprintCallable)
	void UpdateWidgetAll();
	
	UFUNCTION(BlueprintCallable)
	ESlotAction TrySomething(int slotKey);
	
	UFUNCTION(BlueprintCallable)
	ESlotAction TryGrabOrPlaceOne(int slotKey);
	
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
