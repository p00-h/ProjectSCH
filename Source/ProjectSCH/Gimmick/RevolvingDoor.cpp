// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/RevolvingDoor.h"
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
}

void ARevolvingDoor::BeginPlay()
{
	Super::BeginPlay();
}

void ARevolvingDoor::HandleInteract()
{
	if (!bDoorUnlocked)
	{
		InteractText->SetText(FText::FromString(TEXT("Door Locked")));
		return;
	}

	InteractText->SetText(FText::FromString(TEXT("Escaping...")));

	UGameplayStatics::OpenLevel(this, TEXT("Ending"));
}
