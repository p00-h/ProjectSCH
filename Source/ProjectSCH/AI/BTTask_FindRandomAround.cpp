
#include "AI/BTTask_FindRandomAround.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Float.h"
#include "AIController.h"
#include "NavigationSystem.h"

UBTTask_FindRandomAround::UBTTask_FindRandomAround()
{
	NodeName = TEXT("Find Random Around Location");

	// 해당 Key 값으로 Vector(위치)타입만 받도록 필터 설정
	CenterKey.AddVectorFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_FindRandomAround, CenterKey));
	LocationKey.AddVectorFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_FindRandomAround, LocationKey));

	// 해당 Key 값으로 Float(실수)타입만 받도록 필터 설정
	InvestigatingRadius.AddFloatFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_FindRandomAround, InvestigatingRadius));
}

EBTNodeResult::Type UBTTask_FindRandomAround::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	APawn* MyPawn = AIController->GetPawn();
	if (!MyPawn) return EBTNodeResult::Failed;

	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!Blackboard) return EBTNodeResult::Failed;

	UWorld* World = AIController->GetWorld();
	if (!World) return EBTNodeResult::Failed;

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(World);
	if (!NavSystem) return EBTNodeResult::Failed;

	// 중심 좌표 불러오기
	const FName CenterKeyName = CenterKey.SelectedKeyName;
	if (CenterKeyName.IsNone())
	{
		UE_LOG(LogTemp, Warning, TEXT("[FindRandomAround] CenterKey is Not Set"));
		return EBTNodeResult::Failed;
	}
	const FVector Center = Blackboard->GetValueAsVector(CenterKeyName);

	// 탐색 반경 결정
	float Radius = SearchRadius;
	if (InvestigatingRadius.SelectedKeyType == UBlackboardKeyType_Float::StaticClass())
	{
		const float BBRadius = Blackboard->GetValueAsFloat(InvestigatingRadius.SelectedKeyName);
		
		if (BBRadius > 0.f)
		{
			Radius = BBRadius;
		}
	}

	if (Radius <= 0.f)
	{
		UE_LOG(LogTemp, Warning, TEXT("[FindRandomAround] Invalid Search Radius (<=0)"));
		return EBTNodeResult::Failed;
	}

	// 랜덤 위치 찾기
	FNavLocation RandomLocation;
	bool bFound = NavSystem->GetRandomReachablePointInRadius(
		Center,	// 탐색 기반 위치 (중심)
		Radius,	// 탐색 반경
		RandomLocation	// 탐색한 랜덤 위치 저장
	);

	if (bFound)
	{
		Blackboard->SetValueAsVector(LocationKey.SelectedKeyName, RandomLocation.Location);
		return EBTNodeResult::Succeeded;
	}

	UE_LOG(LogTemp, Warning, TEXT("[FindRandomAround] Not Found Random Around Location"));
	return EBTNodeResult::Failed; // 실패
}
