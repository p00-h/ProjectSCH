
#include "AI/BossDemoCharacter.h"
#include "AI/BossAIController.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AISense_Sight.h"


ABossDemoCharacter::ABossDemoCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//// 월드에 배치 혹은 스폰 시, 자동으로 AI 컨트롤러에 빙의
	//AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	//// 기본 능력치 초기화
	//MaxHealth = 100.0f;
	//CurrentHealth = MaxHealth;

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));
	
}

void ABossDemoCharacter::BeginPlay()
{
	Super::BeginPlay();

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
		AnimInstance->Montage_Play(AttackMontage, 1.0f);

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
