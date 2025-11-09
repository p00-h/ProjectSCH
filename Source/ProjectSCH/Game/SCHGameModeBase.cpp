// Fill out your copyright notice in the Description page of Project Settings.


#include "SCHGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "Game/SCHGameInstance.h"
#include "Controller/SCHPlayerController.h"

ASCHGameModeBase::ASCHGameModeBase()
{
	PlayerControllerClass =	ASCHPlayerController::StaticClass();
}

AActor* ASCHGameModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
	USCHGameInstance* GI = Cast<USCHGameInstance>(UGameplayStatics::GetGameInstance(this));

	if (GI && !GI->NextSpawnTag.IsNone())
	{
		TArray<AActor*> Starts;
		UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), Starts);

		for (AActor* Start : Starts)
		{
			if (Start->ActorHasTag(GI->NextSpawnTag))
			{
				UE_LOG(LogTemp, Error, TEXT("Player spawning at: %s"), *GI->NextSpawnTag.ToString());
				return Start;
			}
		}
	}

	return Super::ChoosePlayerStart_Implementation(Player);
}