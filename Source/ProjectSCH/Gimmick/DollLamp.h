// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DollLamp.generated.h"

class UStaticMeshComponent;
class UPointLightComponent;
class USphereComponent;

UCLASS()
class PROJECTSCH_API ADollLamp : public AActor
{
	GENERATED_BODY()

public:
	ADollLamp();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* DollMesh;

	UPROPERTY(VisibleAnywhere)
	UPointLightComponent* DollLight;

	UPROPERTY(VisibleAnywhere)
	USphereComponent* Proximity;

protected:
	FTimerHandle FlickerHandle;      
	FTimerHandle BlinkHandle;
	
	int32 RemainingBlinks = 0;     
    float  BlinkInterval   = 0.1f;  
	bool bPlayerNearby = false;

	UPROPERTY()
	APawn* PlayerPawn = nullptr;

	void BlinkTick();               
	void StartFlicker();
	void StopFlicker();
	void ToggleLight();

	UFUNCTION()
	void OnProximityBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnProximityEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};