
#include "AI/AnimNotify_EnableMovement.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AI/Boss.h" 

void UAnimNotify_EnableMovement::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
    if (!MeshComp) return;

    ACharacter* Character = Cast<ACharacter>(MeshComp->GetOwner());
    if (Character)
    {
        if (UCharacterMovementComponent* MoveComp = Character->GetCharacterMovement())
        {
            MoveComp->SetMovementMode(MOVE_Walking);
        }

        // 보스 전용 동기화
        if (ABoss* Boss = Cast<ABoss>(Character))
        {
            Boss->bIsLeaping = false;
        }
    }
}
