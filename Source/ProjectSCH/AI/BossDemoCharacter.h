
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "BossDemoCharacter.generated.h"

// 공격 애니메이션이 완료되었을 때 브로드캐스트할 델리게이트
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttackFinishedDelegate);

UCLASS()
class PROJECTSCH_API ABossDemoCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABossDemoCharacter();

    UPROPERTY(EditAnywhere, Category = "AI")
    float WalkSpeed = 300.0f; // 걷기 속도
    
    UPROPERTY(EditAnywhere, Category = "AI")
    float RunSpeed = 600.0f; // 달리기 속도

    void SetMovementSpeed(float NewSpeed); // 속도 제어 함수

    UPROPERTY(EditAnywhere, Category = "Combat")
    float AttackDamage = 20.0f;

    // 공격 완료 시 브로드캐스트할 델리게이트
    UPROPERTY(BlueprintAssignable, Category = "Combat")
    FAttackFinishedDelegate OnAttackFinished;

    // 공격 함수
    UFUNCTION(BlueprintCallable, Category = "Combat")
    void Attack();

    // 공격 중지 함수 (BT에서 Abort 시 호출)
    UFUNCTION(BlueprintCallable, Category = "Combat")
    void StopAttack();

    //// Actor의 TakeDamage 함수 재정의 (override)
    //virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

    //// 보스 사망 확인
    //UFUNCTION(BlueprintPure, Category = "Status")
    //bool IsDead() const;

    //// 체력 비율 반환
    //UFUNCTION(BlueprintPure, Category = "Status")
    //float GetHealthRatio() const; 

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

    // StimuliSource 추가 - Perception에 인지 가능한 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    UAIPerceptionStimuliSourceComponent* StimuliSource;

private:
    // 컴포넌트 (Component)
    //UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta = (AllowPrivateAccess = "true"))
    //UWidgetComponent* HealthBarWidgetComponent;

    //// 능력치(Status)
    //UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Status", meta = (AllowPrivateAccess = "true"))
    //float MaxHealth;
    //UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status", meta = (AllowPrivateAccess = "true"))
    //float CurrentHealth;

    // 전투
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
    UAnimMontage* AttackMontage; // 공격 애니메이션 몽타주

    // 몽타주 종료 시 호출될 함수
    UFUNCTION()
    void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void AttackHitCheck();

    //UFUNCTION()
    //void Die();
};
