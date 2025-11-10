// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/ElectricPower.h"
#include "Gimmick/Elevator.h"
#include "Gimmick/JunctionBox.h"
#include "Character/SCHCharacter.h"
#include "Inventory/InventoryComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/TextRenderComponent.h"
#include "Controller/SCHPlayerController.h"
#include "Kismet/GameplayStatics.h"

AElectricPower::AElectricPower()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Game/Fab/Dirty_SciFi_Electrical_Lever_Switch/LastExport.LastExport"));
	if (MeshAsset.Succeeded())
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
	}
}

void AElectricPower::BeginPlay()
{
	Super::BeginPlay();
	TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
	ShowMsg(TEXT("Press E to use Power"));
}

void AElectricPower::HandleInteract()
{
	if (bActivated) return;

	ASCHCharacter* Player = Cast<ASCHCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Player) return;

	UInventoryComponent* Inventory = Player->FindComponentByClass<UInventoryComponent>();
	if (!Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("No InventoryComponent found!"));
		return;
	}

	bool bRemoved = Inventory->RemoveItem(FName("ElectronFuse"));
	if (!bRemoved)
	{
		UpdateMsg(TEXT("Missing Electron Fuse!"));
		TextLight->SetLightColor(FLinearColor(1.0f, 0.0f, 0.0f));
		return;
	}

	bActivated = true;
	UpdateMsg(TEXT("Power Activated!"));
	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));

	ShowInteractUI(true);
	
	if (TargetElevator)
	{
		TargetElevator->ActivateElevator();
	}

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		GI->bPowerActivated = true;
		UE_LOG(LogTemp, Warning, TEXT("Power Activated - Stored in GameInstance"));
		if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
		{
			PC->ShowToast(FText::FromString(TEXT("Find the junction box on the second floor and open it!")),7.0f);
		}
	}
}
