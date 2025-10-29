
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Decorators/BTDecorator_BlackboardBase.h"
#include "BTDecorator_IsInRange.generated.h"


UCLASS()
class PROJECTSCH_API UBTDecorator_IsInRange : public UBTDecorator_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTDecorator_IsInRange();

protected:
	// 조건 검사 함수
	virtual bool CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const override;

	// 공격 가능 거리
	UPROPERTY(EditAnywhere, Category = "AI")
	float AttackRange = 200.0f;
};
