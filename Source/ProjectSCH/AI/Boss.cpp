
#include "AI/Boss.h"
#include "BossAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/Actor.h"
#include "Animation/AnimInstance.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "DrawDebugHelpers.h" 
#include "Character/SCHCharacter.h"

ABoss::ABoss()
{
	bCanRevive = true;
	ReviveDelay = 10.0f;
	ReviveHealth = 1.0f;
	bCanLeap = true;

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->bUseControllerDesiredRotation = true;
		Move->bOrientRotationToMovement = false;
	}
}

void ABoss::UpdateLeapAttackState()
{
	ABossAIController* AICon = Cast<ABossAIController>(GetController());
	if (AICon && AICon->GetBlackboardComponent())
	{
		bool bCanDoLeap = bCanLeapAttack && bCanLeap;
		AICon->GetBlackboardComponent()->SetValueAsBool(TEXT("CanLeapAttack"), bCanDoLeap);
	}
}

void ABoss::Die()
{
	// 중복 처리 방지
	if (bIsDowned) return;

	// 보스 확인 (부활 가능 여부 체크)
	if (!bCanRevive)
	{
		Super::Die();
		return;
	}

	bIsDowned = true;
	bCanLeapAttack = true;

	UpdateLeapAttackState(); // 블랙보드 동기화

	UE_LOG(LogTemp, Warning, TEXT("[Boss] Downed! revive after %.1f seconds"), ReviveDelay);

	// BT 멈춤
	if (AAIController* AICon = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BT = Cast<UBehaviorTreeComponent>(AICon->GetBrainComponent()))
		{
			BT->StopLogic(TEXT("Boss Died"));
		}
	}

	// 이동은 막지 말고 루트모션만 소비되도록
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); 	// 콜리전/AI 정지 처리

	float ReviveMotionTime = ReviveDelay - 2.0f;
	if (ReviveMotionTime > 0.0f)
	{
		GetWorldTimerManager().SetTimer(
			RevivePrepareTimerHandle,
			this,
			&ABoss::PlayReviveMotion,
			ReviveMotionTime,
			false
		);
	}

	// 일정 시간 후 부활
	GetWorldTimerManager().SetTimer(
		ReviveTimerHandle,
		this, 
		&ABoss::Revive, 
		ReviveDelay, 
		false);

	//킬 카운트
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		ASCHCharacter* PlayerChar = Cast<ASCHCharacter>(PlayerController->GetPawn());
		if (PlayerChar)
		{
			PlayerChar->AddBossKill();
		}
	}
}

void ABoss::PlayReviveMotion()
{
	if (!bIsDowned) return;

	if (UAnimInstance* Anim = GetMesh()->GetAnimInstance())
	{
		if (ReviveMontage)
		{
			// 부활 모션 재생
			Anim->StopAllMontages(0.2f); // 혹시 남은 Death 몽타주 중단
			Anim->Montage_Play(ReviveMontage, 1.0f);
		}
	}
}

void ABoss::Revive()
{
	if (!bIsDowned) return;

	bCanLeap = true;
	bIsDowned = false;

	UpdateLeapAttackState(); // 블랙보드 동기화

	// 부활 시 체력 회복
	CurrentHealth = MaxHealth * ReviveHealth;

	// 이동 및 충돌 재활성화
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	if (UAnimInstance* Anim = GetMesh()->GetAnimInstance())
	{
		// 부활 직전 모든 몽타주 정리 (포즈 초기화)
		Anim->StopAllMontages(0.2f);
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
		{
			BehaviorTreeComponent->RestartTree();
		}
	}


	UE_LOG(LogTemp, Warning, TEXT("[Boss] Revived! Health: %.1f"), CurrentHealth);
}

void ABoss::Attack()
{
	Super::Attack(); // 근접 공격 전용
}

void ABoss::LeapAttack(AActor* TargetActor)
{
	if (!TargetActor || !LeapMontage || !bCanLeap) return;

	bIsLeaping = true;
	bCanLeap = false;
	UpdateLeapAttackState();

	/// 타겟 바라보기
	const FVector Dir = (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	SetActorRotation(FRotator(0.f, Dir.Rotation().Yaw, 0.f));

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		// 루트모션이 공중에서도 적용되게
		Move->SetMovementMode(MOVE_Flying);
	}

	// 루트모션 몽타주 재생
	if (UAnimInstance* Anim = GetMesh()->GetAnimInstance())
	{
		Anim->Montage_Play(LeapMontage, 1.0f);
	}

	// 도약 동안 AI 로직 정지
	if (AAIController* AICon = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BT = Cast<UBehaviorTreeComponent>(AICon->GetBrainComponent()))
		{
			BT->PauseLogic(TEXT("Leap RootMotion"));
		}
	}
}

/** 도약 쿨타임 리셋 */
void ABoss::ResetLeap()
{
	bCanLeap = true;
	UpdateLeapAttackState();
}