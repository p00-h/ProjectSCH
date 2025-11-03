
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

protected:
	virtual void Die() override;

	virtual void Attack() override;

	void Revive();

	// 도약 공격 함수
	void LeapAttack(AActor* TargetActor);

	FTimerHandle ReviveTimerHandle;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	bool bIsDowned = false;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	bool bCanRevive = true;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	bool bCanLeap = false;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive", meta = (ClampMin = "1.0"))
	float ReviveDelay = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	float ReviveHealth = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Boss|Revive")
	UAnimMontage* LeapMontage;

	// 도약 공격 파라미터
	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapAttackMinDistance = 500.0f; // 도약 시작 거리

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapForce = 400.0f; // 도약 높이

	UPROPERTY(EditAnywhere, Category = "Boss|Leap")
	float LeapForwardForce = 600.0f; // 전방 도약 거리

private:

};
