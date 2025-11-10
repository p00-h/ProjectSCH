// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/JunctionBox.h"

#include "Controller/SCHPlayerController.h"
#include "Game/SCHGameInstance.h"
#include "Kismet/GameplayStatics.h"

AJunctionBox::AJunctionBox()
{
	PrimaryActorTick.bCanEverTick = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Game/Fab/Junction_box_for_wiring/junction_box_for_wiring.junction_box_for_wiring"));
	if (MeshAsset.Succeeded())
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
	}

	TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
	ShowMsg(TEXT("No Power."));
}

void AJunctionBox::BeginPlay()
{
	Super::BeginPlay();

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GI->bPowerActivated)
		{
			SetPowered(true);
			UpdateMsg(TEXT("Power Restored - Press E"));
		}
	}
}

void AJunctionBox::HandleInteract()
{
	if (!bPowered)
	{
		TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
		UpdateMsg(TEXT("No Electricity!"));
		ShowInteractUI(true);
		return;
	}

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		GI->bDoorUnlocked = true;
		UE_LOG(LogTemp, Warning, TEXT("Door Unlocked - Stored in GameInstance"));
	}

	UpdateMsg(TEXT("You hear a lock\nclick open..."));
	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
	ShowInteractUI(true);
	
	UE_LOG(LogTemp, Warning, TEXT("JunctionBox activated. Door unlocked!"));

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		PC->ShowToast(FText::FromString(TEXT("Escape!")),7.0f);
	}
}

void AJunctionBox::UpdateInteractText(const FString& NewText)
{
	if (InteractText)
	{
		InteractText->SetText(FText::FromString(NewText));
	}
}
