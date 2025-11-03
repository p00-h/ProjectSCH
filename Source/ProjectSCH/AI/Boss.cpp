
#include "AI/Boss.h"
#include "BossAIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "TimerManager.h"

ABoss::ABoss()
{
	bCanRevive = true;
	ReviveDelay = 10.0f;
	ReviveHealth = 0.5f;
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
	UE_LOG(LogTemp, Warning, TEXT("[Boss] Downed! Will revive after %.1f seconds"), ReviveDelay);

	// AI 정지
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
		{
			BehaviorTreeComponent->PauseLogic(TEXT("Boss Downed"));
		}

		AIController->StopMovement();
	}

	// 이동 및 충돌 비활성화
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	GetCharacterMovement()->DisableMovement();

	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		if (DeathMontage)
		{
			AnimInstance->Montage_Play(DeathMontage);
		}
	}

	// 일정 시간 후 부활
	GetWorldTimerManager().SetTimer(
		ReviveTimerHandle,
		this, 
		&ABoss::Revive, 
		ReviveDelay, 
		false);
}

void ABoss::Revive()
{
	if (!bIsDowned) return;

	bCanLeap = true;

	UE_LOG(LogTemp, Warning, TEXT("[Boss] Reviving..."));

	// 부활 시 체력 회복
	CurrentHealth = MaxHealth * ReviveHealth;
	bIsDowned = false;

	// 이동 및 충돌 재활성화
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
		{
			BehaviorTreeComponent->ResumeLogic(TEXT("Boss Revived"));
		}
	}

	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		if (DeathMontage)
		{
			// 사망 모션 역재생
			const float MontageLength = AnimInstance->Montage_Play(DeathMontage, -1.0f);
			AnimInstance->Montage_SetPosition(DeathMontage, DeathMontage->GetPlayLength()); // 끝지점에서 시작
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("[Boss] Revived! Health: %.1f"), CurrentHealth);
}

void ABoss::Attack()
{
	AActor* Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!Player) return; // 유효성 체크

	float Distance = FVector::Dist(Player->GetActorLocation(), GetActorLocation());

	//  기존 근접 공격만
	if (!bCanLeap)
	{
		Super::Attack();
		return;
	}

	// 도약 거리 이상이면 Leap Attack 아니면 근접
	if (Distance > LeapAttackMinDistance)
	{
		LeapAttack(Player);
	}
	else
	{
		Super::Attack();
	}
}

void ABoss::LeapAttack(AActor* TargetActor)
{
	if (!TargetActor || !LeapMontage) return;

	UAnimInstance* Anim = GetMesh()->GetAnimInstance();
	if (!Anim) return;

	// 회전 (플레이어 쪽으로)
	FVector Dir = (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	FRotator NewRot(0, Dir.Rotation().Yaw, 0);
	SetActorRotation(NewRot);

	// 점프 모션 (공격 애니메이션 시작 전)
	LaunchCharacter(FVector(Dir.X, Dir.Y, 0).GetSafeNormal() * LeapForwardForce + FVector(0, 0, LeapForce), true, true);

	Anim->Montage_Play(LeapMontage);

	UE_LOG(LogTemp, Warning, TEXT("[Boss] Leap Attack performed! Distance: %.1f"), FVector::Dist(TargetActor->GetActorLocation(), GetActorLocation()));
}