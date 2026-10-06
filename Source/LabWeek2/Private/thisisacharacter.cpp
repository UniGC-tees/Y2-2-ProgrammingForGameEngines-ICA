// Fill out your copyright notice in the Description page of Project Settings.


#include "thisisacharacter.h"

// Sets default values
Athisisacharacter::Athisisacharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void Athisisacharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void Athisisacharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void Athisisacharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

