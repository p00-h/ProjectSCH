// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BossAIController.generated.h"

/* ***** 전방선언 ***** */
class UBlackboardComponent;
class UBehaviorTreeComponent;
class UBehaviorTree;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UCLASS()
class PROJECTSCH_API ABossAIController : public AAIController
{
	GENERATED_BODY()

public:
	ABossAIController();

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	UBehaviorTree* BossBehaviorTree;

	FORCEINLINE UBlackboardComponent* GetBlackboardComponent() const
	{
		return BlackboardComponent;
	}

	void StartBehaviorTree();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI", meta = (AllowPrivateAccess = "true"))
	UAIPerceptionComponent* AIPerception;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI", meta = (AllowPrivateAccess = "true"))
	UAISenseConfig_Sight* SightConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI", meta = (AllowPrivateAccess = "true"))
	UBlackboardComponent* BlackboardComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI", meta = (AllowPrivateAccess = "true"))
	UBehaviorTree* BehaviorTreeAsset;


	UFUNCTION()
	void OnPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	// 시작 시, 호출 
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

private:

	
};
