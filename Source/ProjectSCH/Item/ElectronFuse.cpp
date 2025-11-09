// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ElectronFuse.h"
#include "Character/SCHCharacter.h"
#include "Inventory/InventoryComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"

AElectronFuse::AElectronFuse()
{
	PrimaryActorTick.bCanEverTick = false;

	ItemID = "ElectronFuse";
	ItemCollisionRadius = 100.0f;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> FuseMesh(
		TEXT("/Game/Fab/Electronic_Fuse/electronic_fuse.electronic_fuse")
	);
	if (FuseMesh.Succeeded())
	{
		StaticMesh->SetStaticMesh(FuseMesh.Object);
	}
}

void AElectronFuse::ActivateItem(AActor* Activator)
{
	if (!Activator) return;

	ASCHCharacter* Player = Cast<ASCHCharacter>(Activator);
	if (!Player) return;

	UInventoryComponent* Inventory = Player->FindComponentByClass<UInventoryComponent>();
	if (Inventory)
	{
		Inventory->AddItem(FName("ElectronFuse"));
		Inventory->OnInventoryUpdated.Broadcast();
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, TEXT("Electron Fuse acquired!"));
		DestroyItem();
	}
}
