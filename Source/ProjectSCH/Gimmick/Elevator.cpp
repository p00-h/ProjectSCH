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
	ShowMsg(TEXT("Power Off"));

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (GI->bPowerActivated)
		{
			bActivated = true;
			TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
			ShowMsg(TEXT("Press E to Use Elevator"));
		}
		else
		{
			TextLight->SetLightColor(FLinearColor(1.0f, 0.1f, 0.0f));
			ShowMsg(TEXT("Power Off"));
		}
	}
}

void AElevator::ActivateElevator()
{
	bActivated = true;

	TextLight->SetLightColor(FLinearColor(0.0f, 1.0f, 0.3f));
	UpdateMsg(TEXT("Press E to Use Elevator"));

	UE_LOG(LogTemp, Warning, TEXT("Elevator: Power Activated!"));
}

void AElevator::HandleInteract()
{
	if (!bActivated || bUsedOnce) return;

	bUsedOnce = true;
	UpdateMsg(TEXT("Elevator Used"));
	UE_LOG(LogTemp, Warning, TEXT("Elevator: Moving to Second Floor..."));

	FString CurrentLevel = GetWorld()->GetMapName();
	CurrentLevel.RemoveFromStart(TEXT("UEDPIE_0_"));

	if (USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		if (CurrentLevel == FName("Basement"))
		{
			GI->NextSpawnTag = FName("FromBasementElevator");
			UE_LOG(LogTemp, Warning, TEXT("NextSpawnTag set to FromBasementElevator"));
		}
		else
		{
			GI->NextSpawnTag = NAME_None;
		}
	}
	
	UGameplayStatics::OpenLevel(this, FName("SecondFloor"));
}
