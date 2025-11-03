// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/InteractableBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	SetRootComponent(MeshComp);

	InteractionZone = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionZone"));
	InteractionZone->SetupAttachment(RootComponent);
	InteractionZone->SetBoxExtent(FVector(150.f, 150.f, 200.f));

	InteractText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("InteractText"));
	InteractText->SetupAttachment(RootComponent);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
	InteractText->SetWorldSize(20.f);
	InteractText->SetVisibility(false);

	TextLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TextLight"));
	TextLight->SetupAttachment(InteractText);
	TextLight->SetIntensity(200.f);
	TextLight->SetLightColor(FLinearColor(1.f, 0.9f, 0.7f));
	TextLight->SetAttenuationRadius(200.f);
	TextLight->SetVisibility(false);

	bPlayerInRange = false;
	bEKeyPressed = false;
	bUpPressed = false;
	bDownPressed = false;
	CachedCharacter = nullptr;
	CachedController = nullptr;
}

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	InteractionZone->OnComponentBeginOverlap.AddDynamic(this, &AInteractableBase::OnOverlapBegin);
	InteractionZone->OnComponentEndOverlap.AddDynamic(this, &AInteractableBase::OnOverlapEnd);
}

void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// FaceToCamera();

	if (!bPlayerInRange || !CachedController) return;

	if (CachedController->IsInputKeyDown(EKeys::E))
	{
		if (!bEKeyPressed)
		{
			HandleInteract();
			bEKeyPressed = true;
		}
	}
	else bEKeyPressed = false;

	if (CachedController->IsInputKeyDown(EKeys::W))
	{
		if (!bUpPressed)
		{
			HandleMoveUp();
			bUpPressed = true;
		}
	}
	else bUpPressed = false;

	if (CachedController->IsInputKeyDown(EKeys::S))
	{
		if (!bDownPressed)
		{
			HandleMoveDown();
			bDownPressed = true;
		}
	}
	else bDownPressed = false;
}

void AInteractableBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                       bool bFromSweep, const FHitResult& SweepResult)
{
	OnPlayerEnter(OtherActor);
}

void AInteractableBase::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	OnPlayerExit(OtherActor);
}

void AInteractableBase::OnPlayerEnter(AActor* OtherActor)
{
	CachedCharacter = Cast<ACharacter>(OtherActor);
	if (!CachedCharacter) return;
	
	CachedController = Cast<APlayerController>(CachedCharacter->GetController());
	bPlayerInRange = true;
	
	ShowInteractUI(true);
}

void AInteractableBase::OnPlayerExit(AActor* OtherActor)
{
	if (OtherActor == CachedCharacter)
	{
		CachedCharacter = nullptr;
		CachedController = nullptr;
		bPlayerInRange = false;
		ShowInteractUI(false);
	}
}

void AInteractableBase::ShowInteractUI(bool bShow)
{
	InteractText->SetVisibility(bShow);
	TextLight->SetVisibility(bShow);
}

void AInteractableBase::FaceToCamera()
{
	if (!InteractText->IsVisible()) return;
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC && PC->PlayerCameraManager)
	{
		FVector CamLoc = PC->PlayerCameraManager->GetCameraLocation();
		FVector ToCamera = CamLoc - InteractText->GetComponentLocation();
		InteractText->SetWorldRotation(FRotationMatrix::MakeFromX(ToCamera).Rotator());
	}
}
