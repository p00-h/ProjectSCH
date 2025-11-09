#include "SCHPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "Character/SCHCharacter.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/FloorSelectorWidget.h"
#include "UI/UInteractPromptWidget.h"

ASCHPlayerController::ASCHPlayerController()
    : InputMappingContext(nullptr)
    , WalkAction(nullptr)
    , LookAction(nullptr)
    , SprintAction(nullptr)
    , CrouchAction(nullptr)
    , ProneAction(nullptr)
    , ZoomAction(nullptr)
{
}

void ASCHPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            if (InputMappingContext)
            {
                Subsystem->AddMappingContext(InputMappingContext, 0);
            }
        }
    }
    if (ItemLogClass)
    {
        ItemLogWidget = CreateWidget<UUserWidget>(this, ItemLogClass);
        if (ItemLogWidget)
        {
            ItemLogWidget->AddToViewport(1);

            ItemMessageBox = Cast<UVerticalBox>(ItemLogWidget->GetWidgetFromName(TEXT("ItemMessageBox")));
        }
    }
}

/* ====================== Floor Selector ====================== */

void ASCHPlayerController::ShowFloorSelector(const TArray<FString>& Options, int32 StartIndex)
{
    if (!FloorSelectorClass) return;

    // 이미 존재하면 제거
    if (FloorSelectorWidget)
    {
        FloorSelectorWidget->RemoveFromParent();
        FloorSelectorWidget = nullptr;
    }

    // 생성 & 표시
    FloorSelectorWidget = CreateWidget<UFloorSelectorWidget>(this, FloorSelectorClass);
    if (!FloorSelectorWidget) return;

    FloorSelectorWidget->SetIsFocusable(true); 
    FloorSelectorWidget->AddToViewport(100);

    // 입력 모드: UI
    FInputModeUIOnly InputMode;
    InputMode.SetWidgetToFocus(FloorSelectorWidget->TakeWidget());
    SetInputMode(InputMode);
    bShowMouseCursor = false; // 텍스트 위젯이라 마우스 필요 없으면 false

    FloorSelectorWidget->OnSetOptions(Options, StartIndex);
    FloorSelectorWidget->SetKeyboardFocus(); 
}

void ASCHPlayerController::MoveFloorSelectorIndex(int32 NewIndex)
{
    if (FloorSelectorWidget)
    {
        FloorSelectorWidget->OnMoveIndex(NewIndex);
    }
}

void ASCHPlayerController::FloorSelector_ConfirmFromUI(int32 Index)
{
    if (OnSelectorConfirm.IsBound())
    {
        OnSelectorConfirm.Execute(Index);
    }
    HideFloorSelector();
}

void ASCHPlayerController::HideFloorSelector()
{
    if (FloorSelectorWidget)
    {
        FloorSelectorWidget->RemoveFromParent();
        FloorSelectorWidget = nullptr;
    }
    SetInputMode(FInputModeGameOnly());
    bShowMouseCursor = false;

    
    SetIgnoreMoveInput(false);
    SetIgnoreLookInput(false);
    if (APawn* P = GetPawn())
    {
        EnableInput(this);
        if (auto* Ch = Cast<ASCHCharacter>(P))
            if (auto* Move = Ch->GetCharacterMovement())
                Move->SetMovementMode(MOVE_Walking);
    }

    OnSelectorClosed.Broadcast();
}

void ASCHPlayerController::ShowFloorSelector(TArray<FString> Array, int32 INT32,
    const TDelegate<void(FPlatformTypes::int32)>& Delegate)
{
    OnSelectorConfirm = Delegate;
    ShowFloorSelector(Array, INT32);
}

/* ====================== Interact Prompt ====================== */

void ASCHPlayerController::ShowPrompt(const FString& Message)
{
    if (!InteractPromptClass) return;

    if (!InteractPromptWidget)
    {
        InteractPromptWidget = CreateWidget<UInteractPromptWidget>(this, InteractPromptClass);
        if (!InteractPromptWidget) return;

        InteractPromptWidget->AddToViewport(50);
    }

    InteractPromptWidget->OnSetMessage(Message);
    InteractPromptWidget->OnShow();
}

void ASCHPlayerController::UpdatePrompt(const FString& Message)
{
    if (InteractPromptWidget)
    {
        InteractPromptWidget->OnSetMessage(Message);
    }
}

void ASCHPlayerController::HidePrompt()
{
    if (InteractPromptWidget)
    {
        InteractPromptWidget->OnHide();
        InteractPromptWidget->RemoveFromParent();
        InteractPromptWidget = nullptr;
    }
}

void ASCHPlayerController::ShowToast(const FText& Message, float Duration)
{
    if (!ToastWidget)
    {
        if (!ToastClass) return;
        ToastWidget = CreateWidget<UUserWidget>(this, ToastClass);
        if (!ToastWidget) return;
        ToastWidget->AddToViewport();

        // 위젯 안 TextBlock 찾기 (이름: Message)
        ToastText = Cast<UTextBlock>(ToastWidget->GetWidgetFromName(TEXT("Message")));
    }

    if (ToastText) ToastText->SetText(Message);
    ToastWidget->SetVisibility(ESlateVisibility::HitTestInvisible);

    // 일정 시간 후 자동 숨김
    GetWorldTimerManager().ClearTimer(ToastTimer);
    GetWorldTimerManager().SetTimer(ToastTimer, this, &ASCHPlayerController::HideToast, Duration, false);
}

void ASCHPlayerController::AddItemMessage(const FText& Message)
{
    
    if (!ItemMessageBox) return;

    // 새로운 텍스트 블록 생성
    UTextBlock* NewText = NewObject<UTextBlock>(ItemMessageBox);
    if (!NewText) return;

    NewText->SetText(Message);
    NewText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
    
    ItemMessageBox->AddChildToVerticalBox(NewText);

    // 자동 제거 (3초 후)
    FTimerHandle TempHandle;
    GetWorldTimerManager().SetTimer(TempHandle, [this, NewText]()
    {
        if (ItemMessageBox && NewText)
        {
            ItemMessageBox->RemoveChild(NewText);
        }
    }, 3.0f, false);
}

void ASCHPlayerController::HideToast()
{
    if (ToastText)
        ToastText->SetVisibility(ESlateVisibility::Collapsed);
}
