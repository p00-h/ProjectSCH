#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "SCHPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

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
protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UUserWidget> InteractPromptClass;

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UUserWidget> FloorSelectorClass;

	// 생성된 위젯 인스턴스
	UPROPERTY() UUserWidget* InteractPrompt = nullptr;
	UPROPERTY() UUserWidget* FloorSelector = nullptr;

	// BP 이벤트(편의용) – 위젯 내 구현에 호출
	UFUNCTION(BlueprintCallable) void ShowPrompt(const FText& Msg);
	UFUNCTION(BlueprintCallable) void UpdatePrompt(const FText& Msg);
	UFUNCTION(BlueprintCallable) void HidePrompt();

	// 층 선택
	DECLARE_DELEGATE_OneParam(FFloorConfirm, int32 /*ChosenIndex*/);

	void ShowFloorSelector(const TArray<FString>& Options, int32 StartIndex, FFloorConfirm OnConfirm);
	void MoveFloorSelectorIndex(int32 NewIndex);
	UFUNCTION(BlueprintCallable, Category="FloorSelector")
	void HideFloorSelector();

	UFUNCTION(BlueprintCallable, Category="FloorSelector")
	void FloorSelector_ConfirmFromUI(int32 Index);
private:
	// 내부 상태
	int32 SelectorIndex = 0;
	TArray<FString> SelectorOptions;
	FFloorConfirm OnSelectorConfirm;

	// 위젯의 BP 구현 함수 호출 헬퍼
	void CallWidgetFunction(UUserWidget* Widget, FName FuncName, void* Params = nullptr);
};

