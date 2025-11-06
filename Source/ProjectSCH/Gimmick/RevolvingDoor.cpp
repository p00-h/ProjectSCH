// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/RevolvingDoor.h"
#include "Game/SCHGameInstance.h"
#include "Kismet/GameplayStatics.h"

ARevolvingDoor::ARevolvingDoor()
{
	PrimaryActorTick.bCanEverTick = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
	TEXT("/Game/Fab/Revolving_Door/revolving_door.revolving_door"));
	if (MeshAsset.Succeeded())
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
	}

	InteractText->SetText(FText::FromString(TEXT("Locked")));
	TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
}

void ARevolvingDoor::BeginPlay()
{
	Super::BeginPlay();

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GI->bDoorUnlocked)
		{
			UnlockDoor();
			InteractText->SetText(FText::FromString(TEXT("Press E to Exit")));
			TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
			UE_LOG(LogTemp, Warning, TEXT("Door already unlocked from previous level."));
		}
	}
}

void ARevolvingDoor::HandleInteract()
{
	if (!bDoorUnlocked)
	{
		InteractText->SetText(FText::FromString(TEXT("Door Locked")));
		TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
		return;
	}

	InteractText->SetText(FText::FromString(TEXT("Escaping...")));
	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));

	UGameplayStatics::OpenLevel(this, TEXT("Ending"));
}
