
#include "BTTask_FindRandomLocation.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"

UBTTask_FindRandomLocation::UBTTask_FindRandomLocation()
{
	// Behavior Tree 내에서의 노드 이름 설정
	NodeName = TEXT("Find Random Location");

	// 해당 Key 값으로 Vector(위치)타입만 받도록 필터 설정
	LocationKey.AddVectorFilter(
		this,
		GET_MEMBER_NAME_CHECKED(UBTTask_FindRandomLocation, LocationKey));
}

EBTNodeResult::Type UBTTask_FindRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	APawn* MyPawn = AIController->GetPawn();
	if (!MyPawn) return EBTNodeResult::Failed;

	UWorld* World = AIController->GetWorld();
	if (!World) return EBTNodeResult::Failed;

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(World);
	if (!NavSystem) return EBTNodeResult::Failed;

	// 랜덤 위치 찾기
	FNavLocation RandomLocation;
	bool bFound = NavSystem->GetRandomReachablePointInRadius(
		MyPawn->GetActorLocation(),	// 탐색 기반 위치 (중심)
		SearchRadius,	// 탐색 반경
		RandomLocation	// 탐색한 랜덤 위치 저장
	);

	if (bFound)
	{
		UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();
		if (BlackboardComponent)
		{
			BlackboardComponent->SetValueAsVector(LocationKey.SelectedKeyName, RandomLocation.Location);

			UE_LOG(LogTemp, Log, TEXT("[FindRandomLocation] Found New Target Random Location: %s"), *RandomLocation.Location.ToString());

			return EBTNodeResult::Succeeded; // 성공
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("[FindRandomLocation] Not Found Random Location"));
	return EBTNodeResult::Failed; // 실패
}

