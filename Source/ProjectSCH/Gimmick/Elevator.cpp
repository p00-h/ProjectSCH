// Fill out your copyright notice in the Description page of Project Settings.


#include "Gimmick/Elevator.h"
#include "Game/SCHGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Components/PointLightComponent.h"
#include "Components/TextRenderComponent.h"

AElevator::AElevator()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
		TEXT("/Game/BigCompanyArchViz/StaticMesh/Probs/SM_Elevator.SM_Elevator"));
	if (MeshAsset.Succeeded())
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
	}
}

void AElevator::BeginPlay()
{
	Super::BeginPlay();

	bActivated = false;
	bUsedOnce = false;

	TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
	InteractText->SetText(FText::FromString(TEXT("Power Off")));

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GI->bPowerActivated)
		{
			bActivated = true;
			TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
			InteractText->SetText(FText::FromString(TEXT("Press E\n to Use Elevator")));
		}
		else
		{
			TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
			InteractText->SetText(FText::FromString(TEXT("Power Off")));
		}
	}
}

void AElevator::ActivateElevator()
{
	bActivated = true;

	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
	InteractText->SetText(FText::FromString(TEXT("Press E\n to Use Elevator")));

	UE_LOG(LogTemp, Warning, TEXT("Elevator: Power Activated!"));
}

void AElevator::HandleInteract()
{
	if (!bActivated || bUsedOnce) return;

	bUsedOnce = true;
	InteractText->SetText(FText::FromString(TEXT("Elevator Used")));
	UE_LOG(LogTemp, Warning, TEXT("Elevator: Moving to Second Floor..."));

	UGameplayStatics::OpenLevel(this, FName("SecondFloor"));
}
