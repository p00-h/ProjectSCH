// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/ExitDoor.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Character/SCHCharacter.h"
#include "Game/SCHGameInstance.h"
#include "GameFramework/PlayerController.h"

AExitDoor::AExitDoor()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Game/Fab/FIRE_DOOR_LOW_POLY/theappxr_PortaAntincendio_NODRACO_standard.theappxr_PortaAntincendio_NODRACO_standard"));
	if (MeshAsset.Succeeded())
		MeshComp->SetStaticMesh(MeshAsset.Object);

	CurrentSelectionIndex = 0;
}

void AExitDoor::BeginPlay()
{
	Super::BeginPlay();
	CurrentLevelName = FName(*UGameplayStatics::GetCurrentLevelName(this));
}

void AExitDoor::HandleInteract()
{
	if (!bPlayerInRange || !CachedCharacter) return;

	if (CurrentLevelName.ToString().Contains("Basic"))
	{
		InteractText->SetText(FText::FromString(TEXT("Game Start")));

		if (!bIsInteracting)
		{
			bIsInteracting = true;
			CachedCharacter->DisableInput(CachedController);
		}

		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		if (PC && PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StartCameraFade(
				0.f,
				1.f,
				1.5f,
				FLinearColor::Black,
				false,
				true);
		}

		FTimerHandle FadeTimerHandle;
		GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [this]()
		{
			if (ACharacter* PC = UGameplayStatics::GetPlayerCharacter(this, 0))
			{
				if (ASCHCharacter* Player = Cast<ASCHCharacter>(PC))
				{
					if (USCHGameInstance* GI = GetGameInstance<USCHGameInstance>())
					{
						GI->SaveFromCharacter(Player);
					}
				}
			}
			UGameplayStatics::OpenLevel(this, FName(TEXT("SecondFloor")));
		}, 1.5f, false);

		return;
	}
	
	if (!bIsInteracting)
	{
		bIsInteracting = true;
		CachedCharacter->DisableInput(CachedController);
	}

	AvailableFloors.Empty();
	FString LevelName = CurrentLevelName.ToString();
	if (LevelName.Contains("FirstFloor"))
		AvailableFloors = { TEXT("SecondFloor"), TEXT("Basement") };
	else if (LevelName.Contains("SecondFloor"))
		AvailableFloors = { TEXT("FirstFloor") };
	else if (LevelName.Contains("Basement"))
		AvailableFloors = { TEXT("FirstFloor") };

	UpdateFloorSelectionText();
}

void AExitDoor::HandleMoveUp()
{
	if (AvailableFloors.Num() == 0) return;
	
	FString LevelName = CurrentLevelName.ToString();
	
	if (LevelName.Contains("FirstFloor"))
		CurrentSelectionIndex = 0;
	else if (LevelName.Contains("Basement"))
		CurrentSelectionIndex = 0;
	else
		return;
	
	ConfirmFloorSelection();
}

void AExitDoor::HandleMoveDown()
{
	if (AvailableFloors.Num() == 0) return;
	
	FString LevelName = CurrentLevelName.ToString();

	if (LevelName.Contains("FirstFloor"))
		CurrentSelectionIndex = 1;
	else if (LevelName.Contains("SecondFloor"))
		CurrentSelectionIndex = 0;
	else
		return;
	
	ConfirmFloorSelection();
}

void AExitDoor::UpdateFloorSelectionText()
{
	FString DisplayText;
	if (CurrentLevelName.ToString().Contains("SecondFloor"))
		DisplayText = TEXT("S: 1F");
	else if (CurrentLevelName.ToString().Contains("FirstFloor"))
		DisplayText = TEXT("W: 2F\nS: B1");
	else if (CurrentLevelName.ToString().Contains("Basement"))
		DisplayText = TEXT("W: 1F");
	else if (CurrentLevelName.ToString().Contains("Basic"))
		DisplayText = TEXT("Game Start");

	InteractText->SetText(FText::FromString(DisplayText));
}

void AExitDoor::ConfirmFloorSelection()
{
	if (AvailableFloors.Num() == 0) return;

	if (bIsInteracting && CachedCharacter && CachedController)
	{
		CachedCharacter->EnableInput(CachedController);
		bIsInteracting = false;
	}
	
	FName TargetLevel = FName(*AvailableFloors[CurrentSelectionIndex]);
	if (!TargetLevel.IsNone())
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
		if (PC && PC->PlayerCameraManager)
		{
			PC->PlayerCameraManager->StartCameraFade(
				0.f,
				1.f,
				1.5f,
				FLinearColor::Black,
				false,
				true
			);
		}

		FTimerHandle FadeTimerHandle;
		GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [this, TargetLevel]()
		{
			if (ACharacter* PC = UGameplayStatics::GetPlayerCharacter(this, 0))
			{
				if (ASCHCharacter* Player = Cast<ASCHCharacter>(PC))
				{
					if (USCHGameInstance* GI = GetGameInstance<USCHGameInstance>())
					{
						GI->SaveFromCharacter(Player);
					}
				}
			}
			UGameplayStatics::OpenLevel(this, TargetLevel);
		}, 1.5f, false);
	}
}
