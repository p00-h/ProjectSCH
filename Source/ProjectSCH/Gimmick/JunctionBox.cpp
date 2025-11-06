// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/JunctionBox.h"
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
	InteractText->SetText(FText::FromString(TEXT("No Power...")));
}

void AJunctionBox::BeginPlay()
{
	Super::BeginPlay();

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GI->bPowerActivated)
		{
			SetPowered(true);
			UpdateInteractText(TEXT("Power Restored - Press E"));
		}
	}
}

void AJunctionBox::HandleInteract()
{
	if (!bPowered)
	{
		TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
		InteractText->SetText(FText::FromString(TEXT("No Electricity!")));
		ShowInteractUI(true);
		return;
	}

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		GI->bDoorUnlocked = true;
		UE_LOG(LogTemp, Warning, TEXT("Door Unlocked - Stored in GameInstance"));
	}

	InteractText->SetText(FText::FromString(TEXT("You hear a lock\n click open...")));
	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
	ShowInteractUI(true);
	
	UE_LOG(LogTemp, Warning, TEXT("JunctionBox activated. Door unlocked!"));
}

void AJunctionBox::UpdateInteractText(const FString& NewText)
{
	if (InteractText)
	{
		InteractText->SetText(FText::FromString(NewText));
	}
}
