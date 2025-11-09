#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "SCHPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UFloorSelectorWidget;
class UInteractPromptWidget;

UCLASS()
class PROJECTSCH_API ASCHPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ASCHPlayerController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* InputMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* WalkAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LookAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* SprintAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* CrouchAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ProneAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* PickUpAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* FireAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ReloadAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ZoomAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ToggleFireAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* InventoryAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LowerAction; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* ItemInterAction; 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LightAction;
protected:
	virtual void BeginPlay() override;


public:
	// ====== Floor Selector 관련 ======
	UFUNCTION(BlueprintCallable, Category="FloorSelector")
	void ShowFloorSelector(const TArray<FString>& Options, int32 StartIndex);

	UFUNCTION(BlueprintCallable, Category="FloorSelector")
	void MoveFloorSelectorIndex(int32 NewIndex);

	UFUNCTION(BlueprintCallable, Category="FloorSelector")
	void FloorSelector_ConfirmFromUI(int32 Index);

	UFUNCTION(BlueprintCallable, Category="FloorSelector")
	void HideFloorSelector();
	void ShowFloorSelector(TArray<FString> Array, int32 INT32, const TDelegate<void(FPlatformTypes::int32)>& Delegate);

protected:
	UPROPERTY(EditAnywhere, Category="FloorSelector")
	TSubclassOf<UFloorSelectorWidget> FloorSelectorClass;

	UPROPERTY()
	UFloorSelectorWidget* FloorSelectorWidget;

public:
	// 확정 델리게이트 (ExitDoor 등에서 바인딩)
	DECLARE_DELEGATE_OneParam(FFloorConfirm, int32);
	FFloorConfirm OnSelectorConfirm;

	DECLARE_MULTICAST_DELEGATE(FOnSelectorClosed);
	FOnSelectorClosed OnSelectorClosed;

	// ====== Interact Prompt 관련 ======
	UFUNCTION(BlueprintCallable, Category="Prompt")
	void ShowPrompt(const FString& Message);

	UFUNCTION(BlueprintCallable, Category="Prompt")
	void UpdatePrompt(const FString& Message);

	UFUNCTION(BlueprintCallable, Category="Prompt")
	void HidePrompt();

protected:
	UPROPERTY(EditAnywhere, Category="Prompt")
	TSubclassOf<UInteractPromptWidget> InteractPromptClass;

	UPROPERTY()
	UInteractPromptWidget* InteractPromptWidget;
	
	public:
        UFUNCTION(BlueprintCallable, Category="UI")
        void ShowToast(const FText& Message, float Duration = 2.5f);
		UFUNCTION(BlueprintCallable, Category="UI")
		void AddItemMessage(const FText& Message);
    protected:
        // 에디터에서 WBP_Toast 지정
        UPROPERTY(EditDefaultsOnly, Category="UI")
        TSubclassOf<UUserWidget> ToastClass;
		UPROPERTY(EditDefaultsOnly, Category="UI")
		TSubclassOf<UUserWidget> ItemLogClass;
    
    private:
        UPROPERTY() UUserWidget* ToastWidget = nullptr;
        UPROPERTY() class UTextBlock* ToastText = nullptr;
        FTimerHandle ToastTimer;
		UPROPERTY() UUserWidget* ItemLogWidget = nullptr;
		UPROPERTY() class UVerticalBox* ItemMessageBox = nullptr;
    
		void HideToast();
};

