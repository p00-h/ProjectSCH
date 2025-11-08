
#pragma once

#include "CoreMinimal.h"
#include "BossDemoCharacter.h"
#include "Boss.generated.h"


UCLASS()
class PROJECTSCH_API ABoss : public ABossDemoCharacter
{
	GENERATED_BODY()

public:
	ABoss();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss|Revive")
	bool bIsDowned = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss|Revive")
	bool bCanRevive = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss|Revive")
	bool bCanLeapAttack = false; // 부활 후 도약 공격 추가 여부

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss|Leap")
	bool bIsLeaping = false; // 현재 도약 중인지 여부

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss|Leap")
	bool bCanLeap = true; // 쿨타임 관리용

	virtual void Die() override;

	virtual void Attack() override;

	void UpdateLeapAttackState();

	UFUNCTION()
	void PlayReviveMotion();

	UFUNCTION()
	void Revive();

	UFUNCTION()
	void LeapAttack(AActor* TargetActor);// 도약 공격 함수

	FTimerHandle ReviveTimerHandle; // 실제 부활 시간

 	FTimerHandle RevivePrepareTimerHandle; // 부활 준비 시간

	FTimerHandle LeapCooldownHandle; // 도약 공격 쿹타임


	UPROPERTY(EditAnywhere, Category = "Boss|Revive", meta = (ClampMin = "1.0"))
	float ReviveDelay = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	float ReviveHealth = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	UAnimMontage* ReviveMontage;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	UAnimMontage* LeapMontage;

	// 도약 공격 파라미터
	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapAttackMinDistance = 300.0f; // 도약 시작 거리

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapForce = 300.0f; // 도약 높이

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapForwardForce = 500.0f; // 전방 도약 거리

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapDamageRadius = 200.0f; // 착지 데미지 범위

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapDamage = 30.0f; // 데미지 수치

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapCooldown = 5.0f; // 도약 쿨타임

	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "KillCount")
	//int32 BossDeathCount = 0; // 킬 카운트
protected:

private:
	// 도약 공격 쿨타임 리셋
	void ResetLeap();

};
