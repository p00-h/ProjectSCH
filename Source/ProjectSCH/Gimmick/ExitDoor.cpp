// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/ExitDoor.h"
#include "CoreMinimal.h"
#include "Kismet/GameplayStatics.h"
#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "Game/SCHGameInstance.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"

AExitDoor::AExitDoor()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Game/Fab/FIRE_DOOR_LOW_POLY/theappxr_PortaAntincendio_NODRACO_standard.theappxr_PortaAntincendio_NODRACO_standard"));
	if (MeshAsset.Succeeded() && MeshComp)
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
	}

	CurrentSelectionIndex = 0;
}

void AExitDoor::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(GetWorld()))
		return;

	if (!IsValid(MeshComp))
		UE_LOG(LogTemp, Warning, TEXT("MeshComp is null in ExitDoor"));
	if (!IsValid(InteractText))
		UE_LOG(LogTemp, Warning, TEXT("InteractText is null in ExitDoor"));

	CurrentLevelName = FName(*UGameplayStatics::GetCurrentLevelName(this));
}

void AExitDoor::HandleInteract()
{
	if (!bPlayerInRange || !IsValid(GetWorld()))
		return;

	if (!IsValid(CachedCharacter) || !IsValid(CachedController))
	{
		UE_LOG(LogTemp, Warning, TEXT("HandleInteract: CachedCharacter or CachedController is invalid"));
		return;
	}

	if (!bIsInteracting)
	{
		bIsInteracting = true;

		CachedCharacter->DisableInput(CachedController);

		if (UCharacterMovementComponent* MoveComp = CachedCharacter->GetCharacterMovement())
		{
			MoveComp->StopMovementImmediately();
			MoveComp->DisableMovement();
		}

		CachedController->SetIgnoreMoveInput(true);
		CachedController->SetIgnoreLookInput(true);
	}

	/*if (CurrentLevelName.ToString().Contains("Basic"))
	{
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
		if (IsValid(PlayerController) && IsValid(PlayerController->PlayerCameraManager))
		{
			PlayerController->PlayerCameraManager->StartCameraFade(
				0.f, 1.f, 1.5f, FLinearColor::Black, false, true);
		}

		FTimerHandle FadeTimerHandle;
		TWeakObjectPtr<AExitDoor> WeakThis(this);

		GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [WeakThis]()
		{
			if (!WeakThis.IsValid() || !IsValid(WeakThis->GetWorld()))
				return;

			ACharacter* Character = UGameplayStatics::GetPlayerCharacter(WeakThis->GetWorld(), 0);
			if (ASCHCharacter* Player = Cast<ASCHCharacter>(Character))
			{
				if (USCHGameInstance* GI = WeakThis->GetGameInstance<USCHGameInstance>())
					GI->SaveFromCharacter(Player);
			}

			if (WeakThis->CachedController)
			{
				WeakThis->CachedController->SetIgnoreMoveInput(false);
				WeakThis->CachedController->SetIgnoreLookInput(false);
			}

			UGameplayStatics::OpenLevel(WeakThis->GetWorld(), FName(TEXT("SecondFloor")));
		}, 1.5f, false);

		return;
	}*/
	
	// 기존처럼 현재 레벨명으로 선택지 구성
	AvailableFloors.Empty();
	const FString LevelName = CurrentLevelName.ToString();
	
	if (LevelName.Contains("FirstFloor"))
		AvailableFloors = { TEXT("Basement"), TEXT("SecondFloor") };
	else if (LevelName.Contains("SecondFloor"))
		AvailableFloors = { TEXT("FirstFloor") };
	else if (LevelName.Contains("Basement"))
		AvailableFloors = { TEXT("FirstFloor") };
	else if (LevelName.Contains("Basic"))
		AvailableFloors = { TEXT("SecondFloor") };

	if (AvailableFloors.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("ExitDoor: AvailableFloors is empty"));
		RestorePlayerControl();                 
		return;
	}

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
	{
		// 닫힘 시 항상 복구
		PC->OnSelectorClosed.AddWeakLambda(this, [this]()
		{
			bIsInteracting = false;
			RestorePlayerControl();
		});

		// 확정 시 처리
		PC->OnSelectorConfirm.Unbind();
		PC->OnSelectorConfirm.BindWeakLambda(this, [this](int32 Chosen)
		{
			CurrentSelectionIndex = Chosen;
			ConfirmFloorSelection();
		});


		if (PC)
		{
			// 표시용 배열 복사 (실제 이동용 AvailableFloors는 그대로 유지)
			TArray<FString> DisplayFloors = AvailableFloors;

			if (LevelName.Contains(TEXT("Basic")))
			{
				for (FString& FloorName : DisplayFloors)
				{
					if (FloorName.Contains(TEXT("SecondFloor")))
					{
						FloorName = TEXT("Game Start");
					}
				}
			}

			// 닫힘 시 항상 복구
			PC->OnSelectorClosed.AddWeakLambda(this, [this]()
			{
				bIsInteracting = false;
				RestorePlayerControl();
			});

			// 확정 시 처리 (이동 로직은 그대로: 내부 값은 'SecondFloor' 유지)
			PC->OnSelectorConfirm.Unbind();
			PC->OnSelectorConfirm.BindWeakLambda(this, [this](int32 Chosen)
			{
				CurrentSelectionIndex = Chosen;
				ConfirmFloorSelection(); // 내부에서 AvailableFloors[Chosen] 사용
			});

			// ✅ 바뀐 표시용 이름으로 UI 띄우기
			PC->ShowFloorSelector(DisplayFloors, CurrentSelectionIndex);

			// 안전 타이머 (네 기존 코드 유지)
			FTimerHandle Safety;
			GetWorld()->GetTimerManager().SetTimer(Safety, [this, PC]()
			{
				if (!IsValid(PC) || PC->GetHUD() == nullptr)
				{
					bIsInteracting = false;
					RestorePlayerControl();
				}
			}, 0.1f, false);
		}
	}
	else
	{
		RestorePlayerControl();
	}

	UE_LOG(LogTemp, Warning, TEXT("[ExitDoor] Level: %s"), *CurrentLevelName.ToString());
	UE_LOG(LogTemp, Warning, TEXT("[ExitDoor] AvailableFloors: %d"), AvailableFloors.Num());
	for (auto& F : AvailableFloors)
	{
		UE_LOG(LogTemp, Warning, TEXT("  - %s"), *F);
	}
}

void AExitDoor::RestorePlayerControl()
{
	if (CachedController)
	{
		CachedController->SetIgnoreMoveInput(false);
		CachedController->SetIgnoreLookInput(false);
	}
	if (CachedCharacter)
	{
		CachedCharacter->EnableInput(CachedController);
		if (auto* Move = CachedCharacter->GetCharacterMovement())
			Move->SetMovementMode(MOVE_Walking);
	}
}

void AExitDoor::HandleMoveUp()
{
	if (AvailableFloors.IsEmpty()) return;

	const FString LevelName = CurrentLevelName.ToString();
	if (LevelName.Contains("FirstFloor") || LevelName.Contains("Basement"))
		CurrentSelectionIndex = 0;
	else
		return;

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
		PC->MoveFloorSelectorIndex(CurrentSelectionIndex);
	
	//ConfirmFloorSelection();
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

	if (auto* PC = Cast<ASCHPlayerController>(UGameplayStatics::GetPlayerController(this,0)))
		PC->MoveFloorSelectorIndex(CurrentSelectionIndex);

	//ConfirmFloorSelection();
}

void AExitDoor::ConfirmFloorSelection()
{
	if (AvailableFloors.IsEmpty() || !IsValid(GetWorld()))
		return;

	if (!AvailableFloors.IsValidIndex(CurrentSelectionIndex))
		return;

	const FString TargetLevelStr = AvailableFloors[CurrentSelectionIndex];
	const FName TargetLevel(*TargetLevelStr);
	if (TargetLevel.IsNone())
		return;

	

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (IsValid(PlayerController) && IsValid(PlayerController->PlayerCameraManager))
	{
		PlayerController->PlayerCameraManager->StartCameraFade(
			0.f, 1.f, 1.5f, FLinearColor::Black, false, true);
	}

	FTimerHandle FadeTimerHandle;
	TWeakObjectPtr<AExitDoor> WeakThis(this);

	GetWorld()->GetTimerManager().SetTimer(FadeTimerHandle, [WeakThis, TargetLevel]()
	{
		if (!WeakThis.IsValid() || !IsValid(WeakThis->GetWorld()))
			return;

		if (ACharacter* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(WeakThis->GetWorld(), 0))
		{
			if (auto* Player = Cast<ASCHCharacter>(PlayerCharacter))
			{
				if (auto* GI = WeakThis->GetGameInstance<USCHGameInstance>())
				{
					GI->SaveFromCharacter(Player);
				}
			}
		}

		if (WeakThis->CachedController)
		{
			WeakThis->CachedController->SetIgnoreMoveInput(false);
			WeakThis->CachedController->SetIgnoreLookInput(false);
		}

		UGameplayStatics::OpenLevel(WeakThis->GetWorld(), TargetLevel);
	}, 1.5f, false);
}

void AExitDoor::UpdateFloorSelectionText()
{
	if (!IsValid(InteractText)) return;

	FString OptionsText;
	const FString LevelName = CurrentLevelName.ToString();

	if (LevelName.Contains("SecondFloor"))
		OptionsText = TEXT("S: 1F");
	else if (LevelName.Contains("FirstFloor"))
		OptionsText = TEXT("W: 2F\nS: B1");
	else if (LevelName.Contains("Basement"))
		OptionsText = TEXT("W: 1F");
	else if (LevelName.Contains("Basic"))
		OptionsText = TEXT("Game Start");

	InteractText->SetText(FText::FromString(OptionsText));
}

void AExitDoor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (CachedController)
	{
		CachedController->SetIgnoreMoveInput(false);
		CachedController->SetIgnoreLookInput(false);
	}

	if (CachedCharacter && CachedCharacter->GetCharacterMovement())
	{
		CachedCharacter->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
	}

	GetWorldTimerManager().ClearAllTimersForObject(this);
	Super::EndPlay(EndPlayReason);
}
