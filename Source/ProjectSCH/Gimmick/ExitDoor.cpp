// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/ExitDoor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "Game/SCHGameInstance.h"
#include "Character/SCHCharacter.h"


AExitDoor::AExitDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	SetRootComponent(DoorMesh);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> DoorMeshAsset(
		TEXT("/Game/Fab/FIRE_DOOR_LOW_POLY/theappxr_PortaAntincendio_NODRACO_standard.theappxr_PortaAntincendio_NODRACO_standard"));
	if (DoorMeshAsset.Succeeded())
	{
		DoorMesh->SetStaticMesh(DoorMeshAsset.Object);
	}

	InteractionZone = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionZone"));
	InteractionZone->SetupAttachment(RootComponent);
	InteractionZone->SetBoxExtent(FVector(150.f, 150.f, 200.f));
	InteractionZone->SetRelativeLocation(FVector(0.f, 0.f, 100.f));

	InteractText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("InteractText"));
	InteractText->SetupAttachment(RootComponent);
	InteractText->SetRelativeLocation(FVector(0.f, 15.f, 170.f));
	InteractText->SetHorizontalAlignment(EHTA_Center);
	InteractText->SetVerticalAlignment(EVRTA_TextCenter);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
	InteractText->SetTextRenderColor(FColor::Black);
	InteractText->SetWorldSize(20.f);
	InteractText->SetVisibility(false);

	TextLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TextLight"));
	TextLight->SetupAttachment(InteractText);
	TextLight->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	TextLight->SetIntensity(200.f);
	TextLight->SetLightColor(FLinearColor(1.f, 0.9f, 0.7f));
	TextLight->SetAttenuationRadius(200.f);
	TextLight->SetVisibility(false);  

	bPlayerInRange = false;
	CachedCharacter = nullptr;
	InteractionState = EInteractionState::Idle;
	CurrentSelectionIndex = 0;
}

void AExitDoor::BeginPlay()
{
	Super::BeginPlay();

	InteractionZone->OnComponentBeginOverlap.AddDynamic(this, &AExitDoor::OnOverlapBegin);
	InteractionZone->OnComponentEndOverlap.AddDynamic(this, &AExitDoor::OnOverlapEnd);

	CurrentLevelName = FName(*UGameplayStatics::GetCurrentLevelName(this));
}

void AExitDoor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                               UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                               bool bFromSweep, const FHitResult& SweepResult)
{
	CachedCharacter = Cast<ACharacter>(OtherActor);
	if (!CachedCharacter) return;

	bPlayerInRange = true;
	CachedController = Cast<APlayerController>(CachedCharacter->GetController());
	
	InteractText->SetVisibility(true);
	TextLight->SetVisibility(true);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
}

void AExitDoor::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == CachedCharacter)
	{
		if (CachedController)
		{
			CachedController->SetIgnoreMoveInput(false);
			CachedController->SetIgnoreLookInput(false);
		}

		CachedCharacter = nullptr;
		CachedController = nullptr;
		bPlayerInRange = false;
		InteractText->SetVisibility(false);
		TextLight->SetVisibility(false);
		InteractionState = EInteractionState::Idle;
	}
}

void AExitDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (InteractText && InteractText->IsVisible())
	{
		APlayerController* PC = GetWorld()->GetFirstPlayerController();
		if (PC && PC->PlayerCameraManager)
		{
			FVector CamLoc = PC->PlayerCameraManager->GetCameraLocation();
			FVector ToCamera = CamLoc - InteractText->GetComponentLocation();
			FRotator LookAtRot = FRotationMatrix::MakeFromX(ToCamera).Rotator();
			InteractText->SetWorldRotation(LookAtRot);
		}
	}

	if (bPlayerInRange && CachedCharacter)
	{
		APlayerController* PC = Cast<APlayerController>(CachedCharacter->GetController());
		if (!PC) return;

		if (PC->IsInputKeyDown(EKeys::E))
		{
			if (!bEKeyPressed)
			{
				HandleInteract();
				bEKeyPressed = true;
			}
		}
		else bEKeyPressed = false;

		if (PC->IsInputKeyDown(EKeys::W))
		{
			if (!bUpPressed)
			{
				HandleMoveUp();
				bUpPressed = true;
			}
		}
		else bUpPressed = false;

		if (PC->IsInputKeyDown(EKeys::S))
		{
			if (!bDownPressed)
			{
				HandleMoveDown();
				bDownPressed = true;
			}
		}
		else bDownPressed = false;
	}
}

void AExitDoor::HandleInteract()
{
	if (!bPlayerInRange) return;
	
	if (InteractionState == EInteractionState::Idle)
	{
		InteractionState = EInteractionState::Selecting;
		
		if (CachedController)
		{
			CachedController->SetIgnoreMoveInput(true);
			CachedController->SetIgnoreLookInput(true);
		}

		AvailableFloors.Empty();

		FString LevelName = CurrentLevelName.ToString();
		if (LevelName.Contains("FirstFloor") || LevelName.Contains("Basic"))
			AvailableFloors = { TEXT("SecondFloor"), TEXT("Basement") };
		else if (LevelName.Contains("SecondFloor"))
			AvailableFloors = { TEXT("FirstFloor") };
		else if (LevelName.Contains("Basement"))
			AvailableFloors = { TEXT("FirstFloor") };

		UpdateFloorSelectionText();
	}
}

void AExitDoor::HandleMoveUp()
{
	if (InteractionState != EInteractionState::Selecting) return;
	if (AvailableFloors.Num() == 0) return;

	if (CurrentLevelName.ToString().Contains("Basement"))
	{
		CurrentSelectionIndex = 0;
	}
	else if (CurrentLevelName.ToString().Contains("FirstFloor") || CurrentLevelName.ToString().Contains("Basic"))
	{
		CurrentSelectionIndex = 0;
	}
	else
	{
		return;
	}

	ConfirmFloorSelection();
}

void AExitDoor::HandleMoveDown()
{
	if (InteractionState != EInteractionState::Selecting) return;
	if (AvailableFloors.Num() == 0) return;

	if (CurrentLevelName.ToString().Contains("SecondFloor"))
	{
		CurrentSelectionIndex = 0;
	}
	else if (CurrentLevelName.ToString().Contains("FirstFloor") || CurrentLevelName.ToString().Contains("Basic"))
	{
		CurrentSelectionIndex = 1;
	}
	else
	{
		return;
	}

	ConfirmFloorSelection();
}

void AExitDoor::UpdateFloorSelectionText()
{
	FString DisplayText;

	if (CurrentLevelName.ToString().Contains("SecondFloor"))
		DisplayText = TEXT("S: 1F");
	else if (CurrentLevelName.ToString().Contains("FirstFloor") || CurrentLevelName.ToString().Contains("Basic"))
		DisplayText = TEXT("W: 2F\nS: B1");
	else if (CurrentLevelName.ToString().Contains("Basement"))
		DisplayText = TEXT("W: 1F");

	InteractText->SetText(FText::FromString(DisplayText));
}

void AExitDoor::ConfirmFloorSelection()
{
	if (AvailableFloors.Num() == 0) return;

	if (CachedController)
	{
		CachedController->SetIgnoreMoveInput(false);
		CachedController->SetIgnoreLookInput(false);
	}

	FName TargetLevel = FName(*AvailableFloors[CurrentSelectionIndex]);
	if (!TargetLevel.IsNone())
	{
		if (ACharacter* PC = UGameplayStatics::GetPlayerCharacter(this, 0))
		{
			if (ASCHCharacter* Player = Cast<ASCHCharacter>(PC))
			{
				if (USCHGameInstance* GI = GetGameInstance<USCHGameInstance>())
				{
					GI->SaveFromCharacter(Player);
				}
				UGameplayStatics::OpenLevel(this, TargetLevel);
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, FString::Printf(TEXT("Health:%f, Stamina:%f"), Player->GetHealth(), Player->GetStamina()));
			}
		}
		UE_LOG(LogTemp, Warning, TEXT("Moving to Level: %s"), *TargetLevel.ToString());
		UGameplayStatics::OpenLevel(this, TargetLevel);
	}

	InteractionState = EInteractionState::Idle;
}
