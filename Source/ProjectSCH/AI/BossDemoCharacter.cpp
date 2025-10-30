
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
#include "DrawDebugHelpers.h" // 디버그 편의를 위해 추가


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

void ABossDemoCharacter::AttackHitCheck()
{
	// 공격 판정 중심 
	const FVector AttackCenter = GetActorLocation() + GetActorForwardVector() * 150.0f;
	// 공격 반경
	const float AttackRadius = 100.0f;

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
