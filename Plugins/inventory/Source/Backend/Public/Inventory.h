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
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	FString Name = TEXT("UNSET NAME");
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	int id = -1;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	int Stack = 1;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
	TObjectPtr<UStaticMesh> Mesh;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Inventory")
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
	
	void StackOrAddIntoItemDataArray(TArray<FDataItem>* itemDataArray, FDataItem item);
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory")
	TMap<int, FDataItem> Inventory;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory")
	int max = 60;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="Inventory", meta=(UIMin=0, UIMax=1000))
	int dropDistance = 150;
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AttemptToAddItem(FDataItem item);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Inventory")
	int FindLowestEmptySlotKey(TMap<int, FDataItem> inv, int startingFrom);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Inventory")
	int FindLowestUsableSlotKey(TMap<int, FDataItem> inv, int startingFrom, int itemID);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool DropItem(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TryGrab(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TryGrabOne(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TryPlace(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TryPlaceOne(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool TrySwap(int slotKey);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Inventory")
	bool IsGrabbingItem();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SillySort();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SortDifferent();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void Scramble();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UpdateWidgetAll();
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	ESlotAction TrySomething(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	ESlotAction TryGrabOrPlaceOne(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void Bin(int slotKey);
	
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void EmptyInvNotGrabbed();
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Inventory")
	FOnPickupSignature OnPickup;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Inventory")
	FOnRejectedSignature OnRejected;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Inventory")
	FOnGrabbedSignature OnGrabbed;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Inventory")
	FOnPlacedSignature OnPlaced;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Inventory")
	FUpdateSlotSignature UpdateSlot;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
