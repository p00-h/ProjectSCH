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
	FName TargetTag = NAME_None;
	
	if (GI && !GI->NextSpawnTag.IsNone())
	{
		TargetTag = GI->NextSpawnTag;
	}

	TArray<AActor*> PlayerStarts;
	UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), PlayerStarts);

	if (!TargetTag.IsNone())
	{
		for (AActor* Start : PlayerStarts)
		{
			if (Start->ActorHasTag(TargetTag))
			{
				UE_LOG(LogTemp, Warning, TEXT("[Spawn] Using NextSpawnTag: %s"), *TargetTag.ToString());
				return Start;
			}
		}
	}

	for (AActor* Start : PlayerStarts)
	{
		if (Start->ActorHasTag(FName(TEXT("DefaultSpawn"))))
		{
			UE_LOG(LogTemp, Warning, TEXT("[Spawn] Fallback to DefaultSpawn for current level"));
			return Start;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("[Spawn] No tagged PlayerStart found — using Super default"));
	return Super::ChoosePlayerStart_Implementation(Player);
}