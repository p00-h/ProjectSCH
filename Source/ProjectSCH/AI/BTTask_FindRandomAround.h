
#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindRandomAround.generated.h"


UCLASS()
class PROJECTSCH_API UBTTask_FindRandomAround : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTTask_FindRandomAround();

protected:
	virtual EBTNodeResult::Type	ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	// 탐색 중심 위치
	UPROPERTY(EditAnywhere, Category = "Balckboard")
	struct FBlackboardKeySelector CenterKey;

	// 탐색 위치 저장 
	UPROPERTY(EditAnywhere, Category = "Balckboard")
	struct FBlackboardKeySelector LocationKey;

	// 탐색 반경
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	struct FBlackboardKeySelector InvestigatingRadius;

	UPROPERTY(EditAnywhere, Category = "Blackboard", meta = (ClampMin = "100.0"))
	float SearchRadius = 500.0f;
};
