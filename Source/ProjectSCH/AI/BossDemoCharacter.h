// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "BossDemoCharacter.generated.h"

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

    void SetMovementSpeed(float NewSpeed);

    //// Actor의 TakeDamage 함수 재정의 (override)
    //virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

    //// 공격 함수
    //UFUNCTION(BlueprintCallable, Category = "Combat")
    //void Attack();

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
    //
    //// 전투
    //UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
    //UAnimMontage* AttackMontage;

    //UFUNCTION()
    //void Die();
};
