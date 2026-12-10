// Fill out your copyright notice in the Description page of Project Settings.


#include "WorldItem.h"

// Sets default values
AWorldItem::AWorldItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	collider = CreateDefaultSubobject<USphereComponent>("StaticMeshComponent");
	
	
	mesh->SetRelativeScale3D(FVector(0.4f));
	collider->SetGenerateOverlapEvents(true);
	collider->SetSphereRadius(225);
	
	RootComponent = mesh;
	
	collider->SetupAttachment(mesh);
	
	collider->OnComponentBeginOverlap.AddDynamic(this, &AWorldItem::Glubular);
}

void AWorldItem::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if (itemData.Mesh != nullptr) mesh->SetStaticMesh(itemData.Mesh);
}

// Called when the game starts or when spawned
void AWorldItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWorldItem::Glubular(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == nullptr) return;
	if (!OtherActor->FindComponentByClass<UInventory>()) return;
	if (OtherActor->FindComponentByClass<UInventory>()->IsA(UInventory::StaticClass()))
	{

		if (OtherActor->FindComponentByClass<UInventory>() == nullptr) return;
		UInventory* inv = OtherActor->FindComponentByClass<UInventory>();
		
		// put in inv
		
		if (inv->AttemptToAddItem(itemData))
		{
			Destroy();
		}
	}
}


// Called every frame
void AWorldItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

