// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "MessageTrigger.generated.h"

UCLASS()
class PROJECTSCH_API AMessageTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	AMessageTrigger();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* TriggerBox;

	UPROPERTY(VisibleAnywhere)
	UTextRenderComponent* MessageText;

	UPROPERTY(EditAnywhere, Category="Message")
	FText Message = FText::FromString(TEXT("Move: W,A,S,D /Crouch: Ctrl"));

	UPROPERTY(EditAnywhere, Category="Message")
	FColor TextColor = FColor::White;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
