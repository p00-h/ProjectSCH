// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/ElectricPower.h"
#include "Gimmick/Elevator.h"
#include "Gimmick/JunctionBox.h"
#include "Character/SCHCharacter.h"
#include "Inventory/InventoryComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/TextRenderComponent.h"
#include "Kismet/GameplayStatics.h"


AElectricPower::AElectricPower()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Game/Fab/Dirty_SciFi_Electrical_Lever_Switch/LastExport.LastExport"));
	if (MeshAsset.Succeeded())
		MeshComp->SetStaticMesh(MeshAsset.Object);
}

void AElectricPower::BeginPlay()
{
	Super::BeginPlay();

	TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
	InteractText->SetText(FText::FromString(TEXT("Press E to use Power")));
}

void AElectricPower::HandleInteract()
{
	if (bActivated || !TargetElevator) return;

	ASCHCharacter* Player = Cast<ASCHCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Player) return;

	UInventoryComponent* Inventory = Player->FindComponentByClass<UInventoryComponent>();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("No InventoryComponent found!"));
		return;
	}

	bool bHasFuse = false;
	for (const FInventorySlot& Slot : Inventory->Items)
	{
		if (Slot.ItemID == FName("ElectronFuse"))
		{
			bHasFuse = true;
			break;
		}
	}

	if (!bHasFuse)
	{
		InteractText->SetText(FText::FromString(TEXT("Missing Electron Fuse!")));
		TextLight->SetLightColor(FLinearColor(1.0f, 0.0f, 0.0f));
		return;
	}

	Inventory->RemoveItem(FName("ElectronFuse"));
	
	bActivated = true;
	UE_LOG(LogTemp, Warning, TEXT("ElectricPower Activated!"));
	TargetElevator->ActivateElevator();

	InteractText->SetText(FText::FromString(TEXT("Power Activated!")));
	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));

	FTimerHandle HideHandle;
	GetWorld()->GetTimerManager().SetTimer(HideHandle, [this]()
	{
		ShowInteractUI(false);
	}, 1.5f, false);

	if (TargetJunctionBox)
	{
		TargetJunctionBox->SetPowered(true);
	}
}