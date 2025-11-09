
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

    // 이동 잠금 플래그
    bool bMovementLocked = false;

    // 움직임 잠금/해제 
    void LockMovement();
    void UnlockMovement();

    UPROPERTY(EditAnywhere, Category = "AI")
    float WalkSpeed = 300.0f; // 걷기 속도
    
    UPROPERTY(EditAnywhere, Category = "AI")
    float RunSpeed = 600.0f; // 달리기 속도

    // 능력치(Status)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
    float MaxHealth = 200.0f; // 최대 체력

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
    float CurrentHealth; // 현재 체력

    UPROPERTY(EditAnywhere, Category = "Combat")
    float AttackDamage = 20.0f; // 공격력

    // 공격 완료 시 브로드캐스트할 델리게이트
    UPROPERTY(BlueprintAssignable, Category = "Combat")
    FAttackFinishedDelegate OnAttackFinished;

    UFUNCTION(BlueprintCallable, Category = "Combat")
    virtual void Attack(); // 공격 함수

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void StopAttack(); // 공격 중지 함수 (BT에서 Abort 시 호출)

    UFUNCTION(BlueprintCallable)
    float GetAttackDamage() const; 

    UFUNCTION(BlueprintPure, Category = "Status")
    bool IsDead() const; // 사망 확인

    UFUNCTION()
    virtual void Die(); // 사망 처리

    void SetMovementSpeed(float NewSpeed); // 속도 제어 함수

    // 현재 피격 중 여부 (중복 재생 방지)
    bool bIsTakeDamage = false;

    void PlayTakeDamage();  // 피격 모션 재생 함수

    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
    UAIPerceptionStimuliSourceComponent* StimuliSource; // StimuliSource 추가 - Perception에 인지 가능한 컴포넌트
    
    // 전투
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    UAnimMontage* AttackMontage; // 공격 애니메이션 몽타주

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    TMap<FName, UAnimMontage*> AttackMontages; // 공격 애니메이션 몽타주 목록

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    UAnimMontage* DeathMontage; // 죽음 애니메이션 몽타주

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    UAnimMontage* TakeDamageMontage;  // 피격 애니메이션 몽타주

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    TMap<FName, UAnimMontage*> TakeDamageMontages; // 피격 애니메이션 몽타주 목록

    UFUNCTION()
    void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);     // 몽타주 종료 시 호출될 함수

    UFUNCTION()
    void OnTakeDamageMontageEnded(UAnimMontage* Montage, bool bInterrupted);

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void AttackHitCheck();
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "KillCount")
    //int32 DemoDeathCount = 0; // 킬 카운트

protected:

private:
  
};
