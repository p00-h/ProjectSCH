
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_MeleeAttack.generated.h"


UCLASS()
class PROJECTSCH_API UBTTask_MeleeAttack : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_MeleeAttack();

protected:
	// Task 실행
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	// Task 중단 (Abort)
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	// Task가 종료될 때 (성공/실패/중단)
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

	// 캐릭터의 OnAttackFinished 델리게이트에 바인딩될 콜백 함수
	UFUNCTION()
	void OnAttackMontageEnded();

	// 현재 Task를 실행 중인 Behavior Tree Component를 저장 (콜백에서 사용하기 위함)
	UPROPERTY()
	UBehaviorTreeComponent* MyOwnerComp;
};
