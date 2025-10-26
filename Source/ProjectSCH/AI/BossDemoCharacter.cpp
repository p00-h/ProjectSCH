
#include "BossDemoCharacter.h"
#include "BossAIController.h"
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

