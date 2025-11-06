
#include "AI/AnimNotify_LeapLanded.h"
#include "AI/Boss.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h" 

void UAnimNotify_LeapLanded::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
    if (ABoss* Boss = Cast<ABoss>(MeshComp->GetOwner()))
    {
        TArray<AActor*> Ignore;
        Ignore.Add(Boss);

        UGameplayStatics::ApplyRadialDamage(
            Boss->GetWorld(),
            Boss->LeapDamage,
            Boss->GetActorLocation(),
            Boss->LeapDamageRadius,
            nullptr,
            Ignore,
            Boss,
            Boss->GetController(),
            true
        );

        DrawDebugSphere(
            Boss->GetWorld(),
            Boss->GetActorLocation(),   // 중심 (보스 위치)
            Boss->LeapDamageRadius,     // 반경
            24,                   // 세그먼트 (정밀도)
            FColor::Red,          // 색상
            false,                // 영구 표시 여부 (false면 일정 시간 후 사라짐)
            2.0f,                 // 표시 시간 (초)
            0,                    // 깊이 우선순위
            2.0f                  // 선 굵기
        );

        UE_LOG(LogTemp, Warning, TEXT("[AnimNotify_ApplyLandingDamage] Landing damage applied"));
    }
}