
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
	SightConfig->SightRadius = 1300.0f; // 시야 거리 (타겟 인식)
	SightConfig->LoseSightRadius = 1800.0f; // 소실 거리 (타겟 인식 해제)
	SightConfig->PeripheralVisionAngleDegrees = 150.0f; // 시야각
	SightConfig->SetMaxAge(10.0f); // 타겟 마지막 위치 기억 유지
	SightConfig->AutoSuccessRangeFromLastSeenLocation = 300.0f; // 플레이어가 살짝 가려져도 시야 유지 가능 거리

	// 감지 대상 설정
	SightConfig->DetectionByAffiliation.bDetectEnemies = true; // 적
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true; // 중립
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true; // 아군

	AIPerception->ConfigureSense(*SightConfig); // 시각 설정 적용
	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation()); // 감각 중 **시각**을 우선으로 설정

	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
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

	StartBehaviorTree();
}

void ABossAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (InPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] AI Controller is controlling %s."), *InPawn->GetName());
	}
}


void ABossAIController::OnPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (Actor != PlayerPawn || !BlackboardComponent) return; // 유효성 체크

	APawn* BossPawn = GetPawn();

	if (!BossPawn) return; // 유효성 체크

	// Perception 이 전달하는 당시 감지 위치
	FVector SensedLocation = Stimulus.StimulusLocation;
	if (SensedLocation.IsNearlyZero() && IsValid(Actor)) // 유효성 체크
	{
		SensedLocation = Actor->GetActorLocation(); // Target Actor의 현재위치
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		// 이미 DiscoveryAnim 실행 중이면 중복 실행 금지
		if (BlackboardComponent->GetValueAsBool(TEXT("bDoDiscoveryAnim")))
		{
			return;
		}

		// 이미 타겟 추적 중이면 DiscoveryAnim 생략
		if (BlackboardComponent->GetValueAsBool(TEXT("CanSeeTarget")))
		{
			return;
		}

		// Blackboard에 정보 저장
		BlackboardComponent->SetValueAsObject(TEXT("TargetActor"), Actor);
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), false); // 조사 보류
		BlackboardComponent->SetValueAsVector(TEXT("TargetLastKnownLocation"), SensedLocation); // 감지한 위치 저장 

		UE_LOG(LogTemp, Log, TEXT("[BossAIController] Saw %s at %s"), *Actor->GetName(), *SensedLocation.ToString());

		// 발견 애니메이션 확률 결정
		const float Chance = FMath::RandRange(0.0f, 1.0f); // 0 ~ 1 사이 랜덤값
		float DiscoveryAnimProbability = 0.35f; // 해당 확률로 발견 애니메이션 실행

		if (Chance < DiscoveryAnimProbability)
		{
			BlackboardComponent->SetValueAsBool(TEXT("DoDiscoveryAnim"), true);
			BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), false); // 추적 시작 X

			UE_LOG(LogTemp, Log, TEXT("[BossAIController] Discovery Animation Triggered!"));
		}
		else
		{
			BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), true); // 추적 시작 O

			UE_LOG(LogTemp, Log, TEXT("[BossAIController] Directly Chase Started!"));
		}
	}
	else
	{ 
		BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), false); // 추적 종료
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), true); // 조사 시작
		BlackboardComponent->SetValueAsVector(TEXT("TargetLastKnownLocation"), SensedLocation); // 감지한 위치 저장 

		UE_LOG(LogTemp, Log, TEXT("[BossAIController] Lost %s last at %s"), *Actor->GetName(), *SensedLocation.ToString());
	}
}

void ABossAIController::StartBehaviorTree()
{
	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[BossAIController] Behavior Tree Asset not set!"));
	}
}
