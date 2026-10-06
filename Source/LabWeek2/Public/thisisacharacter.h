// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "thisisacharacter.generated.h"

UCLASS()
class LABWEEK2_API Athisisacharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	Athisisacharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
