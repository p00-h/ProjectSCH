// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "ExitDoor.generated.h"

UENUM()
enum class EInteractionState : uint8
{
	Idle,
	Selecting
};

UCLASS()
class PROJECTSCH_API AExitDoor : public AActor
{
	GENERATED_BODY()
	
public:	
	AExitDoor();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* DoorMesh;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* InteractionZone;

	UPROPERTY(VisibleAnywhere)
	UTextRenderComponent* InteractText;

	UPROPERTY(VisibleAnywhere)
	UPointLightComponent* TextLight;

	bool bPlayerInRange;
	EInteractionState InteractionState;

	UPROPERTY()
	ACharacter* CachedCharacter;

	FName CurrentLevelName;
	TArray<FString> AvailableFloors;
	int32 CurrentSelectionIndex;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void HandleInteract();
	void HandleMoveUp();
	void HandleMoveDown();
	void UpdateFloorSelectionText();
	void ConfirmFloorSelection();

private:
	bool bEKeyPressed;
	bool bUpPressed;
	bool bDownPressed;

	APlayerController* CachedController;
};




