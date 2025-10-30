
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PlayDiscoveryAnim.generated.h"

UCLASS()
class PROJECTSCH_API UBTTask_PlayDiscoveryAnim : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_PlayDiscoveryAnim();

protected:
	// Task 실행
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemody) override;
	// Task가 종료될 때 (성공/실패/중단)
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

	// 현재 Task를 실행 중인 Behavior Tree Component를 저장 (콜백에서 사용하기 위함)
	UPROPERTY()
	UBehaviorTreeComponent* MyOwnerComp;

	// 몽타주 종료 시 호출될 함수
	UFUNCTION()
	void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UPROPERTY()
	UAnimInstance* AnimInstance;

	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* DiscoveryMontage;	
};
