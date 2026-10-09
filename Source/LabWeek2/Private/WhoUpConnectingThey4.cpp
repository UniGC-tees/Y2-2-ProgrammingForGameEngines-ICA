// Fill out your copyright notice in the Description page of Project Settings.


#include "WhoUpConnectingThey4.h"

void AWhoUpConnectingThey4::Hey()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("hey....."));

	
}

// Sets default values
AWhoUpConnectingThey4::AWhoUpConnectingThey4()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWhoUpConnectingThey4::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWhoUpConnectingThey4::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

