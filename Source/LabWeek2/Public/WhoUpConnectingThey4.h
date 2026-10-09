// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WhoUpConnectingThey4.generated.h"

UCLASS(Blueprintable)
class LABWEEK2_API AWhoUpConnectingThey4 : public AActor
{
	GENERATED_BODY()

public:	
	// Sets default values for this actor's properties
	AWhoUpConnectingThey4();
	
	UFUNCTION(BlueprintCallable)
	void Hey();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
