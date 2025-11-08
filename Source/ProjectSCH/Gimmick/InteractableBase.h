// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "InteractableInterface.h"
#include "InteractableBase.generated.h"

UCLASS(Abstract)
class PROJECTSCH_API AInteractableBase : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	AInteractableBase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* InteractionZone;

	UPROPERTY(VisibleAnywhere)
	UTextRenderComponent* InteractText;

	UPROPERTY(VisibleAnywhere)
	UPointLightComponent* TextLight;

	UPROPERTY()
	ACharacter* CachedCharacter;

	UPROPERTY()
	APlayerController* CachedController;

	bool bPlayerInRange;

	bool bIsInteracting;

	bool bInputBound = false;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	virtual void HandleInteract() override PURE_VIRTUAL(AInteractableBase::HandleInteract, );
	virtual void HandleMoveUp() override {}
	virtual void HandleMoveDown() override {}
	virtual void OnPlayerEnter(AActor* OtherActor) override;
	virtual void OnPlayerExit(AActor* OtherActor) override;
	virtual void ShowInteractUI(bool bShow) override;

	void BindInput(APlayerController* PlayerController);
	void UnbindInput();

	void OnInteractPressed();
	void OnUpPressed();
	void OnDownPressed();

	void ShowMsg(const FString& S);
	void UpdateMsg(const FString& S);
	void HideMsg();
};
