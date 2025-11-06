#include "SCHPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/WidgetBlueprintLibrary.h"



ASCHPlayerController::ASCHPlayerController() : InputMappingContext(nullptr), WalkAction(nullptr), LookAction(nullptr), SprintAction(nullptr), CrouchAction(nullptr), ProneAction(nullptr), ZoomAction(nullptr)
{}

void ASCHPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}

void ASCHPlayerController::ShowPrompt(const FText& Msg)
{
	if (!InteractPrompt && InteractPromptClass)
	{
		InteractPrompt = CreateWidget<UUserWidget>(this, InteractPromptClass);
		InteractPrompt->AddToViewport(1000);
	}
	if (InteractPrompt)
	{
		struct { FText InText; } P{Msg};
		CallWidgetFunction(InteractPrompt, FName("OnSetMessage"), &P);
		CallWidgetFunction(InteractPrompt, FName("OnShow"));
	}
}

void ASCHPlayerController::UpdatePrompt(const FText& Msg)
{
	if (InteractPrompt)
	{
		struct { FText InText; } P{Msg};
		CallWidgetFunction(InteractPrompt, FName("OnSetMessage"), &P);
	}
}

void ASCHPlayerController::HidePrompt()
{
	if (InteractPrompt) CallWidgetFunction(InteractPrompt, FName("OnHide"));
}

void ASCHPlayerController::ShowFloorSelector(const TArray<FString>& Options, int32 StartIndex, FFloorConfirm OnConfirm)
{
	SelectorOptions = Options;
	SelectorIndex   = FMath::Clamp(StartIndex, 0, Options.Num()-1);
	OnSelectorConfirm = OnConfirm;

	if (!FloorSelector && FloorSelectorClass)
	{
		FloorSelector = CreateWidget<UUserWidget>(this, FloorSelectorClass);
		FloorSelector->AddToViewport(1100);
	}

	if (FloorSelector)
	{
		struct { TArray<FString> Options; int32 CurrentIndex; } P{Options, SelectorIndex};
		CallWidgetFunction(FloorSelector, FName("OnSetOptions"), &P);

		// UI 전용 입력(선택사항)
		FInputModeUIOnly Mode;
		Mode.SetWidgetToFocus(FloorSelector->TakeWidget());
		SetInputMode(Mode);
		bShowMouseCursor = true;
	}
}

void ASCHPlayerController::MoveFloorSelectorIndex(int32 NewIndex)
{
	SelectorIndex = FMath::Clamp(NewIndex, 0, SelectorOptions.Num()-1);
	if (FloorSelector)
	{
		struct { int32 NewIndex; } P{SelectorIndex};
		CallWidgetFunction(FloorSelector, FName("OnMoveIndex"), &P);
	}
}

void ASCHPlayerController::HideFloorSelector()
{
	if (FloorSelector)
	{
		FloorSelector->RemoveFromParent();
		FloorSelector = nullptr;
	}
	SetInputMode(FInputModeGameOnly{});
	bShowMouseCursor = false;

	if (OnSelectorConfirm.IsBound())
	{
		OnSelectorConfirm.Unbind();
	}
}

void ASCHPlayerController::FloorSelector_ConfirmFromUI(int32 Index)
{
	// 확정 델리게이트 실행
	if (OnSelectorConfirm.IsBound())
		OnSelectorConfirm.Execute(Index);

	// 위젯 닫고 입력 모드 복귀
	HideFloorSelector();
}

void ASCHPlayerController::CallWidgetFunction(UUserWidget* Widget, FName FuncName, void* Params)
{
	if (!Widget) return;
	UFunction* Fn = Widget->FindFunction(FuncName);
	if (Fn) Widget->ProcessEvent(Fn, Params);
}
