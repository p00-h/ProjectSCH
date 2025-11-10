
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
	PrimaryActorTick.bCanEverTick = false;

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));
}

void ABossDemoCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth; 	// 기본 능력치 초기화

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
	}
}

void ABossDemoCharacter::Attack()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (!AnimInstance)
	{
		OnAttackFinished.Broadcast();
		return;
	}

	UAnimMontage* SelectedMontage = nullptr;

	// 여러 공격 모션 중 랜덤 선택
	if (AttackMontages.Num() > 0)
	{
		TArray<UAnimMontage*> Values;
		AttackMontages.GenerateValueArray(Values);
		int32 RandomIndex = FMath::RandRange(0, Values.Num() - 1);
		SelectedMontage = Values[RandomIndex];
	}
	else
	{
		SelectedMontage = AttackMontage;
	}

	if (SelectedMontage)
	{
		AnimInstance->Montage_Play(SelectedMontage, 1.5f);

		FOnMontageEnded MontageEndedDelegate;
		MontageEndedDelegate.BindUObject(this, &ABossDemoCharacter::OnMontageEnded);
		AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, SelectedMontage);

		UE_LOG(LogTemp, Log, TEXT("[BossDemoCharacter] Attack Started: %s"), *SelectedMontage->GetName());
	}
	else
	{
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

bool ABossDemoCharacter::IsDead() const
{
	return CurrentHealth <= 0.0f;

}
void ABossDemoCharacter::AttackHitCheck()
{
	// 공격 판정 중심 
	const FVector AttackCenter = GetActorLocation() + GetActorForwardVector() * 70.0f;
	// 공격 반경
	const float AttackRadius = 130.0f;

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

void ABossDemoCharacter::LockMovement()
{
	if (AAIController* AI = Cast<AAIController>(GetController()))
		AI->StopMovement();

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->StopMovementImmediately();
		Move->DisableMovement(); // 또는 Move->SetMovementMode(MOVE_None);
	}

	bMovementLocked = true;
}

void ABossDemoCharacter::UnlockMovement()
{
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->SetMovementMode(MOVE_Walking);
	}

	bMovementLocked = false;
}

void ABossDemoCharacter::PlayTakeDamage()
{

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (!AnimInstance) return;

	// 피격 애니메이션 중이더라도 강제 중단
	if (AnimInstance->IsAnyMontagePlaying())
	{
		AnimInstance->StopAllMontages(0.1f);
	}

	// 랜덤 피격 몽타주 선택
	UAnimMontage* SelectedMontage = nullptr;
	if (TakeDamageMontages.Num() > 0) // 유효성 체크
	{
		TArray<UAnimMontage*> Values;
		TakeDamageMontages.GenerateValueArray(Values); // Key값 제외 Value로만 배열 생성
		int32 RandomIndex = FMath::RandRange(0, Values.Num() - 1); // 랜덤 인덱스
		SelectedMontage = Values[RandomIndex]; // Value 배열 내 랜덤 선택
	}
	else
	{
		SelectedMontage = TakeDamageMontage; // 목록이 비어있을 시 기본 모션 적용
	}

	if (!SelectedMontage) return;

	bIsTakeDamage = true;

	LockMovement(); // 움직임 정지

	// 몽타주 먼저 재생 : 즉각 피격 반응 (반응성 개선)
	AnimInstance->OnMontageEnded.RemoveDynamic(this, &ABossDemoCharacter::OnTakeDamageMontageEnded); // 기존 바인딩 해제 (중복 방지)
	AnimInstance->OnMontageEnded.AddDynamic(this, &ABossDemoCharacter::OnTakeDamageMontageEnded);
	AnimInstance->Montage_Play(SelectedMontage, 1.25f);

	// AI 로직 일시정지 (반응 끊김 방지)
	if (AAIController* AICon = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BT = Cast<UBehaviorTreeComponent>(AICon->GetBrainComponent()))
		{
			BT->PauseLogic(TEXT("Take Damage Reaction")); // AI 로직 일시정지
		}
	}
}

void ABossDemoCharacter::OnTakeDamageMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsTakeDamage = false;

	// 이동 재개 (Behavior Tree가 자동으로 다시 실행됨)
	if (AAIController* AICon = Cast<AAIController>(GetController()))
	{
		if (UBehaviorTreeComponent* BehaviorTreeComponent = Cast<UBehaviorTreeComponent>(AICon->GetBrainComponent()))
		{
			BehaviorTreeComponent->ResumeLogic(TEXT("Recovered from Hit")); // 피격 중 정지된 트리 재개
		}
	}

	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		AnimInstance->OnMontageEnded.RemoveDynamic(this, &ABossDemoCharacter::OnTakeDamageMontageEnded); // 이벤트 해제
	}
}

float ABossDemoCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (IsDead()) return 0.0f;

	CurrentHealth -= DamageAmount;
	CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);

	UE_LOG(LogTemp, Warning, TEXT("[BossDemoCharacter] Took Damage: %.1f → Current HP: %.1f"), DamageAmount, CurrentHealth);

	if (DamageCauser) // 피격 시 플레이어 방향 회전 : 피격 시 플레이어가 있음을 인식하도록
	{
		FVector Dir = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		FRotator TargetRot = FRotator(0, Dir.Rotation().Yaw, 0);
		FRotator SmoothRot = FMath::RInterpTo(GetActorRotation(), TargetRot, GetWorld()->GetDeltaSeconds(), 15.0f); // 보간을 통해 부드럽게 회전
		SetActorRotation(SmoothRot);
	}

	// 피격 인식 반응 (Blackboard 업데이트)
	if (AAIController* AICon = Cast<AAIController>(GetController()))
	{
		if (UBlackboardComponent* BB = AICon->GetBlackboardComponent())
		{
			BB->SetValueAsBool(TEXT("CanSeeTarget"), true);
			BB->SetValueAsObject(TEXT("TargetActor"), DamageCauser);
			BB->SetValueAsBool(TEXT("IsInvestigating"), false);
		}
	}

	if (CurrentHealth > 0.0f) // 체력이 0 이하라면 사망 처리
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

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision); // 충돌(Collision) 끄기 (총알이나 공격이 더 안 맞도록)

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance)
	{
		AnimInstance->StopAllMontages(0.2f); // 죽기 전 몽타주 정리

		if (DeathMontage)
		{
			AnimInstance->Montage_Play(DeathMontage, 1.0f); // 죽음 애니메이션 재생
		}
	}
	// 킬 카운트
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		ASCHCharacter* PlayerChar = Cast<ASCHCharacter>(PlayerController->GetPawn());
		if (PlayerChar)
		{
			PlayerChar->AddDemoKill();
		}
	}
	SetLifeSpan(2.7f); // 2초 뒤 제거
}
float ABossDemoCharacter::GetAttackDamage() const
{
	return AttackDamage;
}