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
		TEXT(
			"/Game/Fab/FIRE_DOOR_LOW_POLY/theappxr_PortaAntincendio_NODRACO_standard.theappxr_PortaAntincendio_NODRACO_standard"));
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
	if (!bPlayerInRange || !CachedCharacter || !IsValid(GetWorld()))
		return;

	if (CurrentLevelName.ToString().Contains("Basic"))
	{
		if (InteractText)
			InteractText->SetText(FText::FromString(TEXT("Game Start")));

		if (!bIsInteracting)
		{
			bIsInteracting = true;
			if (CachedCharacter && CachedController)
				CachedCharacter->DisableInput(CachedController);
		}

		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
		if (IsValid(PlayerController) && IsValid(PlayerController->PlayerCameraManager))
		{
			PlayerController->PlayerCameraManager->StartCameraFade(
				0.f, 1.f, 1.5f, FLinearColor::Black, false, true);
		}

		FTimerHandle FadeTimerHandle;
		GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [this]()
		{
			if (!IsValid(this) || !IsValid(GetWorld()))
				return;

			ACharacter* Character = UGameplayStatics::GetPlayerCharacter(this, 0);
			if (ASCHCharacter* Player = Cast<ASCHCharacter>(Character))
			{
				if (USCHGameInstance* GI = GetGameInstance<USCHGameInstance>())
					GI->SaveFromCharacter(Player);
			}
			
			UGameplayStatics::OpenLevel(this, FName(TEXT("SecondFloor")));
		}, 1.5f, false);

		return;
	}

	if (!bIsInteracting)
	{
		bIsInteracting = true;
		if (CachedCharacter && CachedController)
			CachedCharacter->DisableInput(CachedController);
	}

	AvailableFloors.Empty();
	const FString LevelName = CurrentLevelName.ToString();
	
	if (LevelName.Contains("FirstFloor"))
		AvailableFloors = {TEXT("SecondFloor"), TEXT("Basement")};
	else if (LevelName.Contains("SecondFloor"))
		AvailableFloors = {TEXT("FirstFloor")};
	else if (LevelName.Contains("Basement"))
		AvailableFloors = {TEXT("FirstFloor")};

	UpdateFloorSelectionText();
}

void AExitDoor::HandleMoveUp()
{
	if (AvailableFloors.IsEmpty()) return;

	const FString LevelName = CurrentLevelName.ToString();

	if (LevelName.Contains("FirstFloor") || LevelName.Contains("Basement"))
		CurrentSelectionIndex = 0;
	else
		return;

	ConfirmFloorSelection();
}

void AExitDoor::HandleMoveDown()
{
	if (AvailableFloors.IsEmpty()) return;

	const FString LevelName = CurrentLevelName.ToString();
	if (LevelName.Contains("FirstFloor"))
		CurrentSelectionIndex = 1;
	else if (LevelName.Contains("SecondFloor"))
		CurrentSelectionIndex = 0;
	else
		return;

	ConfirmFloorSelection();
}

void AExitDoor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearAllTimersForObject(this);
	Super::EndPlay(EndPlayReason);
}

void AExitDoor::UpdateFloorSelectionText()
{
	if (!InteractText) return;

	FString DisplayText;
	const FString LevelName = CurrentLevelName.ToString();

	if (LevelName.Contains("SecondFloor"))
		DisplayText = TEXT("S: 1F");
	else if (LevelName.Contains("FirstFloor"))
		DisplayText = TEXT("W: 2F\nS: B1");
	else if (LevelName.Contains("Basement"))
		DisplayText = TEXT("W: 1F");
	else if (LevelName.Contains("Basic"))
		DisplayText = TEXT("Game Start");

	InteractText->SetText(FText::FromString(DisplayText));
}

void AExitDoor::ConfirmFloorSelection()
{
	if (AvailableFloors.Num() == 0 || !IsValid(GetWorld()))
		return;

	const FName TargetLevel = FName(*AvailableFloors[CurrentSelectionIndex]);
	if (TargetLevel.IsNone())
		return;

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (IsValid(PlayerController) && IsValid(PlayerController->PlayerCameraManager))
	{
		PlayerController->PlayerCameraManager->StartCameraFade(
			0.f, 1.f, 1.5f, FLinearColor::Black, false, true);
	}

	FTimerHandle FadeTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [this, TargetLevel]()
	{
		if (!IsValid(this) || !IsValid(GetWorld()))
			return;

		ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(this, 0);
		if (ASCHCharacter* Player = Cast<ASCHCharacter>(PlayerCharacter))
		{
			if (USCHGameInstance* GI = GetGameInstance<USCHGameInstance>())
				GI->SaveFromCharacter(Player);
		}
		
		UGameplayStatics::OpenLevel(this, TargetLevel);
	}, 1.5f, false);
}
