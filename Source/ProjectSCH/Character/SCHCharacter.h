#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SCHCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
class USkeletalMeshComponent;
class USpotLightComponent;
struct FInputActionValue;

UCLASS()
class PROJECTSCH_API ASCHCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	ASCHCharacter();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCapsuleComponent* CapsuleComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USkeletalMeshComponent* SkeletalComp; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HandLight")
	USpotLightComponent* HandLight;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void Walk(const FInputActionValue& Value);
	UFUNCTION()
	void Look(const FInputActionValue& Value);
	UFUNCTION()
	void SprintStart(const FInputActionValue& Value);
	UFUNCTION()
	void SprintEnd(const FInputActionValue& Value);
	UFUNCTION()
	void CrouchStart(const FInputActionValue& Value);
	UFUNCTION()
	void CrouchEnd(const FInputActionValue& Value);
	UFUNCTION()
	void ProneStart(const FInputActionValue& Value);
	UFUNCTION()
	void ProneEnd(const FInputActionValue& Value);
	UFUNCTION()
	void Reload(const FInputActionValue& Value);
	UFUNCTION()
	void ZoomStart(const FInputActionValue& Value);
	UFUNCTION()
	void ZoomEnd(const FInputActionValue& Value);
	UFUNCTION()
	void Fire(const FInputActionValue& Value);


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float DelayBeforeBlink; // 라이트 깜빡이기 까지 지연 시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float BlinkDuration; // 깜빡이는 총 지속시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	float BlinkInterval; // 깜빡일 때 토글 간격
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flashlight")
	bool bEndStateOn; // 깜빡이 완료 후 최종 상태
	UPROPERTY(EditDefaultsOnly, Category = "Crouch")
	float CrouchedHalfHeight;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float WalkSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float SprintSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float CrouchSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MoveSpeed")
	float ProneSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crouch")
	FVector CrouchEyeOffset;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mouse")
	float MouseSpeed;

	UFUNCTION(BlueprintCallable, Category = "SpotLight")
	void PickUpPistol();

private:

	FTimerHandle TimerHandle_Delay;
	FTimerHandle TimerHandle_Blink;
	FTimerHandle TimerHandle_EndBlink;

	bool IsBlinking;
	bool LightOn;

	void BeginBlinkSequence();
	void ToggleHandLight();
	void FinishBlinkSequence();
	void ClearBlinkTimers();

	float DefaultHalfHeight;
	float TargetHalfHeight;
	float CurrentHalfHeight;
	float CapsuleInterpSpeed;
	bool bIsCrouchingSmooth;

	};
