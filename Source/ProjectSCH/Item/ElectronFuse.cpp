// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ElectronFuse.h"
#include "Character/SCHCharacter.h"
#include "Inventory/InventoryComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Controller/SCHPlayerController.h"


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
	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->ShowToast(FText::FromString(TEXT("Turn On The enerator in the basement")),7.0f);
	}
	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->AddItemMessage(FText::FromString(TEXT("Fuse +1")));
	}
}
