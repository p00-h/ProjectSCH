
#include "AI/BTTask_MeleeAttack.h"
#include "BossAIController.h"
#include "BossDemoCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

UBTTask_MeleeAttack::UBTTask_MeleeAttack()
{
	NodeName = TEXT("Melee Attack");

	// 이 Task가 Latent Action을 사용하고, 
	// AbortTask 및 OnTaskFinished 콜백을 수신함을 알림
	bNotifyTaskFinished = true;
	MyOwnerComp = nullptr;
}

EBTNodeResult::Type UBTTask_MeleeAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	// OwnerComp를 저장해 둠 (콜백 함수에서 사용)
	MyOwnerComp = &OwnerComp;

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	ABossDemoCharacter* BossPawn = Cast<ABossDemoCharacter>(AIController->GetPawn());
	if (!BossPawn)
	{
		return EBTNodeResult::Failed;
	}

	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!Blackboard)
	{
		return EBTNodeResult::Failed;
	}

	AActor* TargetActor = Cast<AActor>(Blackboard->GetValueAsObject(TEXT("TargetActor")));
	if (!TargetActor)
	{
		return EBTNodeResult::Failed;
	}

	// 공격 전 타겟을 바라보도록 즉시 회전
	FVector DirectionToTarget = (TargetActor->GetActorLocation() - BossPawn->GetActorLocation()).GetSafeNormal();
	FRotator LookAtRotation = FRotator(0, DirectionToTarget.Rotation().Yaw, 0);
	BossPawn->SetActorRotation(LookAtRotation);

	// 공격의 Root Motion 제어를 위한 움직임 제어
	if (UCharacterMovementComponent* MovementComponent = BossPawn->GetCharacterMovement())
	{
		MovementComponent->StopMovementKeepPathing();
	}

	// 델리게이트 바인딩 - 캐릭터의 공격이 끝나면 OnAttackMontageEnded 함수 호출
	BossPawn->OnAttackFinished.AddDynamic(this, &UBTTask_MeleeAttack::OnAttackMontageEnded);

	// 공격 실행
	BossPawn->Attack();

	// 즉시 종료하지 않고 OnAttackMontageEnded()가 호출될 때까지 대기
	return EBTNodeResult::InProgress;
}

// 캐릭터로부터 공격이 끝났다는 신호(델리게이트)를 받았을 때 호출됨
void UBTTask_MeleeAttack::OnAttackMontageEnded()
{
	// 유효성 체크 (AbortTask에 의해 이미 null이 되었을 수 있음)
	if (MyOwnerComp)
	{
		// 델리게이트 해제
		if (AAIController* AIController = MyOwnerComp->GetAIOwner())
		{
			if (ABossDemoCharacter* BossPawn = Cast<ABossDemoCharacter>(AIController->GetPawn()))
			{
				BossPawn->OnAttackFinished.RemoveDynamic(this, &UBTTask_MeleeAttack::OnAttackMontageEnded);
			}
		}

		// Behavior Tree에게 Task가 성공적으로 완료되었음을 알림
		FinishLatentTask(*MyOwnerComp, EBTNodeResult::Succeeded);
		MyOwnerComp = nullptr; // 정리
	}
}

// Task가 중간에 중단되었을 때 (플레이어가 시야에서 사라져 상위 노드가 바뀌었을 때)
EBTNodeResult::Type UBTTask_MeleeAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController)
	{
		ABossDemoCharacter* BossPawn = Cast<ABossDemoCharacter>(AIController->GetPawn());
		if (BossPawn)
		{
			// 캐릭터의 공격 애니메이션을 중지시킴
			BossPawn->StopAttack();

			// 바인딩된 델리게이트 해제
			BossPawn->OnAttackFinished.RemoveDynamic(this, &UBTTask_MeleeAttack::OnAttackMontageEnded);
		}
	}

	MyOwnerComp = nullptr; // 콜백이 호출되어도 무시
	return EBTNodeResult::Aborted;
}

// Task가 어떤 이유로든 (Succeeded, Failed, Aborted) 종료될 때 호출	
void UBTTask_MeleeAttack::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	// AbortTask가 아닌 다른 이유로 종료되었는데(예: Succeeded)
	// MyOwnerComp가 여전히 유효하다면(즉, OnAttackMontageEnded가 아직 호출 안됨?)
	// 델리게이트가 남아있을 수 있으므로 확실하게 해제
	if (TaskResult != EBTNodeResult::Aborted && MyOwnerComp)
	{
		if (AAIController* AIController = OwnerComp.GetAIOwner())
		{
			if (ABossDemoCharacter* BossPawn = Cast<ABossDemoCharacter>(AIController->GetPawn()))
			{
				BossPawn->OnAttackFinished.RemoveDynamic(this, &UBTTask_MeleeAttack::OnAttackMontageEnded);
			}
		}
	}

	MyOwnerComp = nullptr; // 정리
}