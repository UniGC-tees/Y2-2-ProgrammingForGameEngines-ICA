// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AC_Inventory.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "PhysicalItem.generated.h"

// Fill out your copyright notice in the Description page of Project Settings.
UCLASS(Blueprintable, BlueprintType)
class APhysicalItem : public AActor
{
	GENERATED_BODY()
public:
	/** Please add a function description */
	//UFUNCTION(BlueprintCallable)
	//void AttemptMoveIntoInventory(AActor* actor, bool print debug, bool& success);

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Default")
	USphereComponent* collider;

	/** Please add a variable description */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Default")
	UStaticMeshComponent* mesh;

	/** Please add a variable description */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Default")
	USceneComponent* DefaultSceneRoot;

	/** Please add a variable description */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="ItemData")
	FSillyItem itemData;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void Glubular(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	APhysicalItem();
	virtual void OnConstruction(const FTransform& Transform) override;
};
