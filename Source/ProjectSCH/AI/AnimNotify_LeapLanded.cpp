
#include "AI/AnimNotify_LeapLanded.h"
#include "Boss.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DrawDebugHelpers.h"

void UAnimNotify_LeapLanded::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (!MeshComp) return;

	ABoss* Boss = Cast<ABoss>(MeshComp->GetOwner());
	if (!Boss) return;

	UWorld* World = Boss->GetWorld();
	if (!World) return;

	// 도약 상태 종료
	Boss->bIsLeaping = false;
	
	// 이동 복원 (루트 모션 종료 후 다시 걷기 가능)
	if (UCharacterMovementComponent* MoveComp = Boss->GetCharacterMovement())
	{
		MoveComp->SetMovementMode(MOVE_Walking);
		MoveComp->Velocity = FVector::ZeroVector;
	}

	// 착지 데미지 적용
	const float Damage = Boss->LeapDamage;       
	const float Radius = Boss->LeapDamageRadius; 
	if (Damage > 0.f && Radius > 0.f)
	{
		TArray<AActor*> IgnoreActors;
		IgnoreActors.Add(Boss);

		UGameplayStatics::ApplyRadialDamage(
			Boss,
			Damage,
			Boss->GetActorLocation(),
			Radius,
			nullptr,
			IgnoreActors,
			Boss,
			Boss->GetController(),
			true
		);

		DrawDebugSphere(World, Boss->GetActorLocation(), Radius, 24, FColor::Red, false, 1.5f);
	}

	// 도약 쿨타임 재시작
	if (Boss->LeapCooldown > 0.f)
	{
		World->GetTimerManager().SetTimer(
			Boss->LeapCooldownHandle,
			[Boss]()
			{
				Boss->bCanLeap = true;
				Boss->UpdateLeapAttackState();
			},
			Boss->LeapCooldown,
			false
		);
	}

	UE_LOG(LogTemp, Log, TEXT("[LeapLanded] Boss landed. DamageRadius=%.1f | Cooldown=%.1fs"), Radius, Boss->LeapCooldown);
}