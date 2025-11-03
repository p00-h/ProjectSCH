// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/ArrowComponent.h"
#include "SpawnBossAI.generated.h"

UCLASS()
class PROJECTSCH_API ASpawnBossAI : public AActor
{
	GENERATED_BODY()

public:
	ASpawnBossAI();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, Category="Spawn")
	UBoxComponent* Trigger;

	UPROPERTY(VisibleAnywhere, Category="Spawn")
	UTextRenderComponent* InteractText;

	UPROPERTY(VisibleAnywhere, Category="Spawn")
	UPointLightComponent* TextLight;

	UPROPERTY(VisibleAnywhere, Category="Spawn")
	UArrowComponent* SpawnPoint;

	UPROPERTY(EditAnywhere, Category="Spawn")
	TSubclassOf<APawn> BossPawnClass;

	UPROPERTY(EditAnywhere, Category="Spawn")
	bool bSpawnOnlyOnce = true;

	UPROPERTY(VisibleAnywhere, Category="Spawn")
	bool bAlreadySpawned = false;

	UPROPERTY()
	ACharacter* CachedCharacter = nullptr;

	UPROPERTY()
	APlayerController* CachedController = nullptr;

	bool bPlayerInRange = false;
	bool bEKeyPressed = false; 

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void HandleInteract();

	void SpawnBoss();
};