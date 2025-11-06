// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/JunctionBox.h"
#include "Kismet/GameplayStatics.h"

AJunctionBox::AJunctionBox()
{
	PrimaryActorTick.bCanEverTick = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
	TEXT("/Game/Fab/Junction_box_for_wiring/junction_box_for_wiring.junction_box_for_wiring"));
	if (MeshAsset.Succeeded())
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
	}

	InteractText->SetText(FText::FromString(TEXT("No Power...")));
}

void AJunctionBox::BeginPlay()
{
	Super::BeginPlay();
}

void AJunctionBox::HandleInteract()
{
	if (!bPowered)
	{
		InteractText->SetText(FText::FromString(TEXT("No Electricity!")));
		return;
	}

	InteractText->SetText(FText::FromString(TEXT("A lock clicks open somewhere...")));

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	
	ShowInteractUI(false);
}