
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

ABoss::ABoss()
{
	bCanRevive = true;
	ReviveDelay = 10.0f;
	ReviveHealth = 1.0f;
	bCanLeap = true;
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

	// AI 정지
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
		{
			BehaviorTreeComponent->StopTree(EBTStopMode::Forced);
		}

		AIController->StopMovement();
	}

	// 이동 및 충돌 비활성화
	GetCharacterMovement()->SetMovementMode(MOVE_None);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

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
			UE_LOG(LogTemp, Warning, TEXT("[Boss] Revive Montage started (ReviveMontage)"));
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

	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim) return;

	bIsLeaping = true;
	bCanLeap = false;

	UpdateLeapAttackState(); // 블랙보드 동기화

	// 이동 가능 상태 보장
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	AAIController* AICon = Cast<AAIController>(GetController());
	if (AICon) AICon->StopMovement(); // 도약 중 PathFollowing 중지

	if (Anim)
	{
		FVector Dir = (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		SetActorRotation(FRotator(0.f, Dir.Rotation().Yaw, 0.f));

		Anim->Montage_Play(LeapMontage, 1.0f);

		FVector LaunchVel = Dir * LeapForwardForce + FVector(0, 0, LeapForce);
		LaunchCharacter(LaunchVel, true, true);
	}


	UE_LOG(LogTemp, Warning, TEXT("[Boss] Leap Attack performed! Distance: %.1f"), FVector::Dist(TargetActor->GetActorLocation(), GetActorLocation()));
}

void ABoss::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	if (bIsLeaping)
	{
		bIsLeaping = false;

		// 잠깐 딜레이 후 착지 데미지 적용
		FTimerHandle DamageDelayHandle;
		GetWorldTimerManager().SetTimer(
			DamageDelayHandle, [this]()
			{
				TArray<AActor*> IgnoreActors;
				IgnoreActors.Add(this);

				AController* InstigatorController = GetController();

				UGameplayStatics::ApplyRadialDamage(
					GetWorld(),              // WorldContextObject
					LeapDamage,              // 피해량
					GetActorLocation(),      // 중심 좌표
					LeapDamageRadius,        // 반경
					nullptr,                 // DamageTypeClass (기본 nullptr)
					IgnoreActors,            // IgnoreActors
					this,                    // 공격자 액터
					InstigatorController,    // 공격자의 컨트롤러
					true                     // 전체 데미지 적용 여부
				);

				DrawDebugSphere(
					GetWorld(),
					GetActorLocation(),   // 중심 (보스 위치)
					LeapDamageRadius,     // 반경
					24,                   // 세그먼트 (정밀도)
					FColor::Red,          // 색상
					false,                // 영구 표시 여부 (false면 일정 시간 후 사라짐)
					2.0f,                 // 표시 시간 (초)
					0,                    // 깊이 우선순위
					2.0f                  // 선 굵기
				);

				UE_LOG(LogTemp, Warning, TEXT("[Boss] Landed Damage applied (Delayed)"));

			}, 
			1.0f, 
			false);

		GetCharacterMovement()->SetMovementMode(MOVE_Walking);

		// AI 재개
		if (AAIController* AICon = Cast<AAIController>(GetController()))
		{
			if (UBehaviorTreeComponent* BT = Cast<UBehaviorTreeComponent>(AICon->GetBrainComponent()))
				BT->RestartTree(); // BT 재시작 (시퀀스 탈출)
		}

		GetWorldTimerManager().SetTimer(
			LeapCooldownHandle, 
			[this]()
			{
				bCanLeap = true;
				UpdateLeapAttackState(); // 쿨타임 해제
			}, 
			LeapCooldown, 
			false);

		UE_LOG(LogTemp, Warning, TEXT("[Boss] Landed damage applied"));
	}
}