
#include "BossAIController.h"
#include "TimerManager.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "BossDemoCharacter.h"

ABossAIController::ABossAIController()
{
	// 지각(Perception) 컴포넌트 생성
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	SetPerceptionComponent(*AIPerception); // AI Controller 지각 컴포넌트 지정

	// 시각(Sight) 세부 설정 객체 생성
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1500.0f; // 시야 거리 (타겟 인식)
	SightConfig->LoseSightRadius = 2000.0f; // 소실 거리 (타겟 인식 해제)
	SightConfig->PeripheralVisionAngleDegrees = 90.0f; // 시야각
	SightConfig->SetMaxAge(5.0f); // 타겟 마지막 위치 기억 유지

	// 감지 대상 설정
	SightConfig->DetectionByAffiliation.bDetectEnemies = true; // 적
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true; // 중립
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true; // 아군

	AIPerception->ConfigureSense(*SightConfig); // 시각 설정 적용
	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation()); // 감각 중 **시각**을 우선으로 설정

	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
	//BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("UBehaviorTreeComponent"));
}

void ABossAIController::BeginPlay()
{
	Super::BeginPlay();

	// Perception
	if (AIPerception) // 유효성 체크
	{
		// 타겟 발견 시, 반응 설정
		AIPerception->OnTargetPerceptionUpdated.AddDynamic( // 타겟 감지 업데이트
			this, // 실행 객체
			&ABossAIController::OnPerceptionUpdated // 호출 함수
		);
	}

	// Blackboard
	if (BlackboardComponent) // 유효성 체크
	{
		BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), false);
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), false);
		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Blackboard initialized successfully"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Blackboard Component not found!"));
	}

	// MoveToRandomLocation() 타이머 설정 - 무작위 순찰 3초마다 호출
	GetWorldTimerManager().SetTimer(
		RandomMoveTimer, // 타이머 핸들
		this, // 함수 실행 객체
		&ABossAIController::MoveToRandomLocation, // 실행 함수
		3.0f, // 반복 주기 (Rate)
		true, // 반복 여부 (Loop)
		1.0f  //첫 실행 지연 시간 (First Delay)
	);
}

void ABossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (InPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] AI Controller is controlling %s."), *InPawn->GetName());
	}
}

void ABossAIController::MoveToRandomLocation()
{
	APawn* MyPawn = GetPawn(); // 조종할 Pawn 불러오기
	if (!MyPawn) // 유효성 체크
	{
		UE_LOG(LogTemp, Error, TEXT("[BossAIController] No Pawn to control."));
	}

	UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(GetWorld()); // NavMeshBoundsVolume 불러오기
	if (!NavSystem) // 유효성 체크
	{
		UE_LOG(LogTemp, Error, TEXT("[BossAIController] Could not find Navigation System."));
	}

	FNavLocation RandomLocation; // 위치 정보
	bool bFoundLocation = NavSystem->GetRandomReachablePointInRadius( // 랜덤 이동 위치 탐색 (성공 시 True)
		MyPawn->GetActorLocation(), // 중심 위치
		MoveRadius,					// 이동 반경
		RandomLocation				// 이동 지점 저장 
	);

	if (bFoundLocation) // 랜덤 위치 탐색 성공 시
	{
		MoveToLocation(RandomLocation.Location); // 이동 지점으로 이동 

		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Move target: %s"), *RandomLocation.Location.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Could not find a reachable location."));
	}
}

void ABossAIController::OnPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (Actor != PlayerPawn || !BlackboardComponent) // 유효성 체크
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		// Blackboard에 정보 저장
		BlackboardComponent->SetValueAsObject(TEXT("TargetActor"), Actor);
		BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), true);
		BlackboardComponent->SetValueAsVector(TEXT("TargetLastKnownLocation"), Actor->GetActorLocation());
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), false);

		UE_LOG(LogTemp, Warning, TEXT("[BosAIController] Saw Something! %s"), *Actor->GetName());

		DrawDebugString(
			GetWorld(),
			Actor->GetActorLocation() + FVector(0, 0, 100),
			FString::Printf(TEXT("SaW: %s"), *Actor->GetName()),
			nullptr,
			FColor::Green,
			2.0f,
			true
		);
	}
	else
	{
		BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), false);
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), true);

		UE_LOG(LogTemp, Warning, TEXT("[BosAIController] Missed it! %s"), *Actor->GetName());

		DrawDebugString(
			GetWorld(),
			Actor->GetActorLocation() + FVector(0, 0, 100),
			FString::Printf(TEXT("Missed: %s"), *Actor->GetName()),
			nullptr,
			FColor::Red,
			2.0f,
			true
		);
	}
}
