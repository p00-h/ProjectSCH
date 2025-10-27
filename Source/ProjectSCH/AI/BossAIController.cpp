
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
	SightConfig->SightRadius = 1000.0f; // 시야 거리 (타겟 인식)
	SightConfig->LoseSightRadius = 1200.0f; // 소실 거리 (타겟 인식 해제)
	SightConfig->PeripheralVisionAngleDegrees = 180.0f; // 시야각
	SightConfig->SetMaxAge(5.0f); // 타겟 마지막 위치 기억 유지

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

	if (Actor != PlayerPawn || !BlackboardComponent) // 유효성 체크
	{
		return;
	}

	APawn* BossPawn = GetPawn();

	if (!BossPawn) return; 

	if (Stimulus.WasSuccessfullySensed())
	{
		// Blackboard에 정보 저장
		BlackboardComponent->SetValueAsObject(TEXT("TargetActor"), Actor);
		BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), true); // 추적 시작
		BlackboardComponent->SetValueAsVector(TEXT("TargetLastKnownLocation"), Actor->GetActorLocation()); // 대상 발견 위치 저장 
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), false); // 조사 보류

		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Saw Something! %s"), *Actor->GetName());

		DrawDebugString(
			GetWorld(),
			BossPawn->GetActorLocation() + FVector(0, 0, 100),
			FString::Printf(TEXT("SaW: %s"), *Actor->GetName()),
			nullptr,
			FColor::Green,
			2.0f,
			true
		);
	}
	else
	{
		BlackboardComponent->SetValueAsVector(TEXT("TargetLastKnownLocation"), Actor->GetActorLocation()); // 대상 발견 위치 저장 
		BlackboardComponent->SetValueAsBool(TEXT("CanSeeTarget"), false); // 추적 종료
		BlackboardComponent->SetValueAsBool(TEXT("IsInvestigating"), true); // 조사 시작

		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Missed it! %s"), *Actor->GetName());

		DrawDebugString(
			GetWorld(),
			BossPawn->GetActorLocation() + FVector(0, 0, 100),
			FString::Printf(TEXT("Missed: %s"), *Actor->GetName()),
			nullptr,
			FColor::Red,
			2.0f,
			true
		);
	}
}

void ABossAIController::StartBehaviorTree()
{
	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
		UE_LOG(LogTemp, Warning, TEXT("[BossAIController] Behavior Tree started"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[BossAIController] Behavior Tree Asset not set!"));
	}
}
