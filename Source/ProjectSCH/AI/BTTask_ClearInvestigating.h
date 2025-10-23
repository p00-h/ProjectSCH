
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_ClearInvestigating.generated.h"

UCLASS()
class PROJECTSCH_API UBTTask_ClearInvestigating : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_ClearInvestigating();

	// Task 실행 시 호출되는 핵심 함수
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
