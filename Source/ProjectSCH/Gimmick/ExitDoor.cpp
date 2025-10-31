// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/ExitDoor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"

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
	InteractText->SetRelativeLocation(FVector(0.f, 10.f, 190.f));
	InteractText->SetHorizontalAlignment(EHTA_Center);
	InteractText->SetVerticalAlignment(EVRTA_TextCenter);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
	InteractText->SetTextRenderColor(FColor::Black);
	InteractText->SetWorldSize(35.f);
	InteractText->SetVisibility(false);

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
	InteractText->SetVisibility(true);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
}

void AExitDoor::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == CachedCharacter)
	{
		CachedCharacter = nullptr;
		bPlayerInRange = false;
		InteractText->SetVisibility(false);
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
		if (PC && PC->IsInputKeyDown(EKeys::E))
		{
			HandleInteract();
		}
		else if (PC && PC->IsInputKeyDown(EKeys::Up))
		{
			HandleMoveUp();
		}
		else if (PC && PC->IsInputKeyDown(EKeys::Down))
		{
			HandleMoveDown();
		}
	}
}

void AExitDoor::HandleInteract()
{
	if (!bPlayerInRange) return;

	if (InteractionState == EInteractionState::Idle)
	{
		InteractionState = EInteractionState::Selecting;
		AvailableFloors.Empty();

		FString LevelName = CurrentLevelName.ToString();
		if (LevelName.Contains("FirstFloor"))
			AvailableFloors = { TEXT("SecondFloor"), TEXT("Basement") };
		else if (LevelName.Contains("SecondFloor") || LevelName.Contains("Basic"))
			AvailableFloors = { TEXT("FirstFloor") };
		else if (LevelName.Contains("Basement"))
			AvailableFloors = { TEXT("FirstFloor") };

		UpdateFloorSelectionText();
	}
	else if (InteractionState == EInteractionState::Selecting)
	{
		ConfirmFloorSelection();
	}
}

void AExitDoor::HandleMoveUp()
{
	if (InteractionState != EInteractionState::Selecting) return;
	if (AvailableFloors.Num() == 0) return;

	if (CurrentLevelName.ToString().Contains("Basement") ||
		CurrentLevelName.ToString().Contains("FirstFloor"))
	{
		CurrentSelectionIndex = 0;
		UpdateFloorSelectionText();
	}
}

void AExitDoor::HandleMoveDown()
{
	if (InteractionState != EInteractionState::Selecting) return;
	if (AvailableFloors.Num() == 0) return;

	if (CurrentLevelName.ToString().Contains("FirstFloor"))
	{
		CurrentSelectionIndex = 1;
		UpdateFloorSelectionText();
	}
}

void AExitDoor::UpdateFloorSelectionText()
{
	FString DisplayText;

	if (CurrentLevelName.ToString().Contains("SecondFloor") || CurrentLevelName.ToString().Contains("Basic"))
		DisplayText = TEXT("↓ 1F");
	else if (CurrentLevelName.ToString().Contains("FirstFloor"))
		DisplayText = TEXT("↑ 2F\n↓ B1");
	else if (CurrentLevelName.ToString().Contains("Basement"))
		DisplayText = TEXT("↑ 1F");

	InteractText->SetText(FText::FromString(DisplayText));
}

void AExitDoor::ConfirmFloorSelection()
{
	if (AvailableFloors.Num() == 0) return;
	FName TargetLevel = FName(*AvailableFloors[CurrentSelectionIndex]);
	if (!TargetLevel.IsNone())
	{
		UGameplayStatics::OpenLevel(this, TargetLevel);
	}
}
