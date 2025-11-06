// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FogController.generated.h"

class AExponentialHeightFog;
class UNiagaraSystem;
class UNiagaraComponent;
class USpotLightComponent;
class ASCHCharacter;

UCLASS()
class PROJECTSCH_API AFogController : public AActor
{
	GENERATED_BODY()

public:
	AFogController();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

public:
	UFUNCTION(BlueprintCallable, Category="Fog")
	void RebindPlayer(class ASCHCharacter* NewPlayer);
	
private:
	UPROPERTY()
	ASCHCharacter* Player = nullptr;

	UPROPERTY()
	USpotLightComponent* Flashlight = nullptr;

	UPROPERTY()
	AExponentialHeightFog* FogActor = nullptr;

	UPROPERTY(EditAnywhere, Category = "FX")
	UNiagaraSystem* DustFX = nullptr;

	UPROPERTY()
	UNiagaraComponent* DustInstance = nullptr;

	void CreateOrAdoptFog();
	void SpawnOrReattachDust();
	void UpdateFogDensity(float DeltaTime);

	void RebindIfNeeded();
};
