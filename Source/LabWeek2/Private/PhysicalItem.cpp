// Fill out your copyright notice in the Description page of Project Settings.


#include "PhysicalItem.h"

// Sets default values
APhysicalItem::APhysicalItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	collider = CreateDefaultSubobject<USphereComponent>("StaticMeshComponent");
	
	
	mesh->SetRelativeScale3D(FVector(0.4f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh>
	meshAsset (TEXT("'StaticMesh'/Engine/EditorMeshes")); // does not work...
	if (meshAsset.Succeeded()) mesh->SetStaticMesh(meshAsset.Object);
	collider->SetGenerateOverlapEvents(true);
	collider->SetSphereRadius(225);
	
	RootComponent = mesh;
	
	collider->SetupAttachment(mesh);
	
	collider->OnComponentBeginOverlap.AddDynamic(this, &APhysicalItem::Glubular);
}

// Called when the game starts or when spawned
void APhysicalItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void APhysicalItem::Glubular(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("glubular...."));
	
	if (OtherActor == nullptr) return;
	if (!OtherActor->FindComponentByClass<UAC_Inventory>()) return;
	if (OtherActor->FindComponentByClass<UAC_Inventory>()->IsA(UAC_Inventory::StaticClass()))
	{

		if (OtherActor->FindComponentByClass<UAC_Inventory>() == nullptr) return;
		UAC_Inventory* inv = OtherActor->FindComponentByClass<UAC_Inventory>();
		
		// put in inv
		
		if (inv->AttemptToAddItem(itemData))
		{
			Destroy();
		}
	}
}


// Called every frame
void APhysicalItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

