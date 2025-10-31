
#include "AI/BossDemoCharacter.h"
#include "AI/BossAIController.h"
#include "Character/SCHCharacter.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AISense_Sight.h"
#include "Kismet/GameplayStatics.h" 
#include "Engine/World.h"
#include "DrawDebugHelpers.h" 


ABossDemoCharacter::ABossDemoCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));
	
}

void ABossDemoCharacter::BeginPlay()
{
	Super::BeginPlay();

	// 기본 능력치 초기화
	CurrentHealth = MaxHealth;

	if (StimuliSource) // 유효성 체크
	{
		StimuliSource->RegisterForSense(TSubclassOf<UAISense_Sight>()); // 시각에 감지 가능하도록 등록 
		StimuliSource->RegisterWithPerceptionSystem(); // Perception 시스템에 등록
	}
}

void ABossDemoCharacter::SetMovementSpeed(float NewSpeed)
{
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = NewSpeed;
		UE_LOG(LogTemp, Warning, TEXT("[BossDemoCharacter] Speed changed: %.1f"), NewSpeed);
	}
}

void ABossDemoCharacter::Attack()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && AttackMontage)
	{
		// 몽타주 재생
		AnimInstance->Montage_Play(AttackMontage, 1.5f);

		// 몽타주 종료 이벤트에 함수 바인딩
		FOnMontageEnded MontageEndedDelegate;
		MontageEndedDelegate.BindUObject(this, &ABossDemoCharacter::OnMontageEnded);
		AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, AttackMontage);

		UE_LOG(LogTemp, Log, TEXT("[BossDemoCharacter] Attack Started"));
	}
	else
	{
		// 몽타주가 없으면 즉시 종료 알림
		UE_LOG(LogTemp, Warning, TEXT("[BossDemoCharacter] AttackMontage is not set!"));
		OnAttackFinished.Broadcast();
	}
}

void ABossDemoCharacter::StopAttack()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && AttackMontage && AnimInstance->Montage_IsPlaying(AttackMontage))
	{
		// 몽타주 중지
		AnimInstance->Montage_Stop(0.1f, AttackMontage); // 0.1초 블렌드 아웃
		UE_LOG(LogTemp, Log, TEXT("[BossDemoCharacter] Attack Stopped (Aborted)"));
	}
}

void ABossDemoCharacter::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (bInterrupted)
	{
		UE_LOG(LogTemp, Log, TEXT("[BossDemoCharacter] Attack Interrupted"));
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("[BossDemoCharacter] Attack Finished"));
	}

	// 델리게이트 브로드캐스트 (BTTask에게 알림)
	OnAttackFinished.Broadcast();
}

void ABossDemoCharacter::AttackHitCheck()
{
	// 공격 판정 중심 
	const FVector AttackCenter = GetActorLocation() + GetActorForwardVector() * 200.0f;
	// 공격 반경
	const float AttackRadius = 150.0f;

	// 판정 감지를 위한 오브젝트 타입 설정
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn)); // Pawn 채널만 감지

	// 무시할 액터
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);

	// 충돌(Overlap)감지 대상 액터 
	TArray<AActor*> OverlappedActors;

	// 구체 범위 내 액터 찾기
	bool bHit = UKismetSystemLibrary::SphereOverlapActors(
		GetWorld(),
		AttackCenter, 
		AttackRadius,
		ObjectTypes,
		nullptr,
		ActorsToIgnore,
		OverlappedActors
	);

	// 디버그용 공격 범위 표시
	DrawDebugSphere(GetWorld(), AttackCenter, AttackRadius, 12, FColor::Red, false, 2.0f);

	if (bHit)
	{
		for (AActor* HitActor : OverlappedActors)
		{
			// 플레이어인지 확인
			if (HitActor && HitActor->IsA(ASCHCharacter::StaticClass()))
			{
				// 언리얼 내 데미지 시스템 활용
				UGameplayStatics::ApplyDamage(
					HitActor,			// 데미지를 입을 Actor
					AttackDamage,		// 데미지양
					GetController(),	// 데미지를 줄 컨트롤러 (AIController)
					this,				// 데미지를 준 Actor 
					nullptr				// 데미지 타입 (기본값)
				);
			}

			UE_LOG(LogTemp, Warning, TEXT("[BossDemoCharacter] Attack Hit Player: %s, Damage: %f"), *HitActor->GetName(), AttackDamage);

			break;
		}
	}

}

bool ABossDemoCharacter::IsDead() const
{
	return CurrentHealth <= 0.0f;
}

void ABossDemoCharacter::PlayTakeDamage()
{
	if (bIsTakeDamage || !TakeDamageMontage) return;

	// 피격 중 이동 중지
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();

		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
		{
			BehaviorTreeComponent->PauseLogic(TEXT("Take Damage Reaction"));
		}
	}

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (!AnimInstance) return;

	bIsTakeDamage = true;

	// 먼저 기존 바인딩 해제 (중복 방지)
	AnimInstance->OnMontageEnded.RemoveDynamic(this, &ABossDemoCharacter::OnTakeDamageMontageEnded);
	AnimInstance->OnMontageEnded.AddDynamic(this, &ABossDemoCharacter::OnTakeDamageMontageEnded);

	AnimInstance->Montage_Play(TakeDamageMontage, 1.0f);
}

void ABossDemoCharacter::OnTakeDamageMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage == TakeDamageMontage)
	{
		bIsTakeDamage = false;

		// 이동 재개 (Behavior Tree가 자동으로 다시 실행됨)
		if (AAIController* AICon = Cast<AAIController>(GetController()))
		{
			// MoveTo 태스크나 Patrol이 다시 작동할 수 있게 활성화
			if (UCharacterMovementComponent* MoveComponent = GetCharacterMovement())
			{
				MoveComponent->SetMovementMode(MOVE_Walking);  // 이동 가능
			}

			if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AICon->GetBrainComponent()))
			{
				// 피격 중 정지된 트리 재개
				BehaviorTreeComponent->ResumeLogic(TEXT("Recovered from Hit"));
			}
		}

		// 안전하게 해제
		if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
		{
			AnimInstance->OnMontageEnded.RemoveDynamic(this, &ABossDemoCharacter::OnTakeDamageMontageEnded);
		}
	}
}

float ABossDemoCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (IsDead()) return 0.0f;

	CurrentHealth -= DamageAmount;
	CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);

	UE_LOG(LogTemp, Warning, TEXT("[BossDemoCharacter] Took Damage: %.1f → Current HP: %.1f"), DamageAmount, CurrentHealth);

	// 체력이 0 이하라면 사망 처리
	if (CurrentHealth > 0.0f)
	{
		PlayTakeDamage();
	}
	else
	{
		Die();
	}

	return DamageAmount;
}

void ABossDemoCharacter::Die()
{
	UE_LOG(LogTemp, Error, TEXT("[BossDemoCharacter] Boss Died!"));

	// 이동 AI 멈추기
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();

		// AI 비헤이비어 트리 정지
		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AIController->GetBrainComponent()))
		{
			if (BehaviorTreeComponent->IsRunning())
			{
				BehaviorTreeComponent->StopTree(EBTStopMode::Safe);
			}
		}
	}

	// 충돌(Collision) 끄기 (총알이나 공격이 더 안 맞도록)
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 애니메이션 재생 - 죽음 모션
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		AnimInstance->StopAllMontages(0.2f);

		// 죽음 애니메이션
		if (DeathMontage)
		{
			AnimInstance->Montage_Play(DeathMontage, 1.0f);
			UE_LOG(LogTemp, Warning, TEXT("[BossDemoCharacter] Death Montage Played."));
		}
	}

	// 이후 삭제
	SetLifeSpan(2.0f); // 2초 뒤 제거
}