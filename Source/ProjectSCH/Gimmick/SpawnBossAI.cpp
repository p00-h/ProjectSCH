// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/SpawnBossAI.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"

ASpawnBossAI::ASpawnBossAI()
{
	PrimaryActorTick.bCanEverTick = true;
	
	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(RootComponent);
	Trigger->SetBoxExtent(FVector(150.f, 150.f, 200.f));
	Trigger->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
	Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	InteractText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("InteractText"));
	InteractText->SetupAttachment(RootComponent);
	InteractText->SetText(FText::FromString(TEXT("Press E")));
	InteractText->SetHorizontalAlignment(EHTA_Center);
	InteractText->SetVerticalAlignment(EVRTA_TextCenter);
	InteractText->SetWorldSize(28.f);
	InteractText->SetRelativeLocation(FVector(0.f, 0.f, 180.f));
	InteractText->SetVisibility(false);

	TextLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TextLight"));
	TextLight->SetupAttachment(InteractText);
	TextLight->SetIntensity(200.f);
	TextLight->SetLightColor(FLinearColor(1.f, 0.9f, 0.7f));
	TextLight->SetAttenuationRadius(220.f);
	TextLight->SetVisibility(false);

	SpawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("SpawnPoint"));
	SpawnPoint->SetupAttachment(RootComponent);
	SpawnPoint->SetRelativeLocation(FVector(100.f, 0.f, 0.f));
}

void ASpawnBossAI::BeginPlay()
{
	Super::BeginPlay();

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASpawnBossAI::OnOverlapBegin);
	Trigger->OnComponentEndOverlap.AddDynamic(this, &ASpawnBossAI::OnOverlapEnd);
}

void ASpawnBossAI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bPlayerInRange) return;

	APlayerController* PC = CachedController ? CachedController
											 : UGameplayStatics::GetPlayerController(this, 0);

	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("[SpawnBossAI] InRange but NO PlayerController"));
		return;
	}

	const bool bNowDown = PC->IsInputKeyDown(EKeys::E);
	
	if (bNowDown && !bEKeyPressed)
	{
		UE_LOG(LogTemp, Warning, TEXT("[SpawnBossAI] E pressed -> HandleInteract()"));
		HandleInteract();
		bEKeyPressed = true;
	}
	else if (!bNowDown)
	{
		bEKeyPressed = false;
	}
}

void ASpawnBossAI::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ACharacter* Char = Cast<ACharacter>(OtherActor))
	{
		CachedCharacter = Char;
		CachedController = Cast<APlayerController>(Char->GetController());
		bPlayerInRange = true;

		InteractText->SetText(FText::FromString(TEXT("Press E to Spawn Boss")));
		InteractText->SetVisibility(true);
		TextLight->SetVisibility(true);
	}
}

void ASpawnBossAI::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	if (OtherActor == CachedCharacter)
	{
		bPlayerInRange = false;
		CachedCharacter = nullptr;
		CachedController = nullptr;

		InteractText->SetVisibility(false);
		TextLight->SetVisibility(false);
	}
}

void ASpawnBossAI::HandleInteract()
{
	if (bSpawnOnlyOnce && bAlreadySpawned) return;
	if (!BossPawnClass) return;

	SpawnBoss();
}

void ASpawnBossAI::SpawnBoss()
{
	const FTransform SpawnTM = SpawnPoint->GetComponentTransform();

	APawn* SpawnedPawn = nullptr;

	SpawnedPawn = UAIBlueprintHelperLibrary::SpawnAIFromClass(
		this, BossPawnClass, nullptr, SpawnTM.GetLocation(), SpawnTM.Rotator(),  true);

	if (!SpawnedPawn)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		SpawnedPawn = GetWorld()->SpawnActor<APawn>(BossPawnClass, SpawnTM, Params);
	}

	if (SpawnedPawn)
	{
		bAlreadySpawned = true;
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("Boss Spawned!"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Boss spawn failed. Check BossPawnClass or spawn area."));
	}
}

