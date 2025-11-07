// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/RevolvingDoor.h"
#include "Game/SCHGameInstance.h"
#include "Kismet/GameplayStatics.h"

ARevolvingDoor::ARevolvingDoor()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	if (MeshComp)
	{
		static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
			TEXT("/Game/Fab/Revolving_Door/revolving_door.revolving_door"));
		if (MeshAsset.Succeeded())
			MeshComp->SetStaticMesh(MeshAsset.Object);
	}

	if (TextLight)
	{
		TextLight->SetupAttachment(RootComponent);
		TextLight->SetIntensity(500.f);
	}

	ShowMsg(TEXT("Locked"));
	if (TextLight)
		TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
}

void ARevolvingDoor::BeginPlay()
{
	Super::BeginPlay();

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GI->bDoorUnlocked)
		{
			bDoorUnlocked = true;
			UpdateMsg(TEXT("Press E to Exit"));
			if (TextLight)
				TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
		}
		else
		{
			UpdateMsg(TEXT("Locked"));
			if (TextLight)
				TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
		}
	}
}

void ARevolvingDoor::HandleInteract()
{
	if (!bDoorUnlocked)
	{
		UpdateMsg(TEXT("Door Locked"));
		if (TextLight)
			TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
		return;
	}

	UpdateMsg(TEXT("Escaping..."));
	if (TextLight)
		TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));

	TWeakObjectPtr<ARevolvingDoor> WeakThis(this);
	GetWorld()->GetTimerManager().SetTimerForNextTick([WeakThis]()
	{
		if (!WeakThis.IsValid() || !IsValid(WeakThis->GetWorld())) return;
		UGameplayStatics::OpenLevel(WeakThis->GetWorld(), TEXT("Ending"));
	});
}