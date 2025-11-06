#include "PaperInteraction_Item.h"
#include "Blueprint/UserWidget.h"
#include "Character/SCHCharacter.h"
#include "Controller/SCHPlayerController.h"
#include "Kismet/GameplayStatics.h"

APaperInteraction_Item::APaperInteraction_Item()
{
	ItemID = "Paper";
}
void APaperInteraction_Item::OnPickup(ASCHCharacter* Picker)
{
	if (!Picker) return; 
	if (ASCHPlayerController* PC = Cast<ASCHPlayerController>(Picker->GetController()))
	{
		Picker->InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
	}
	DestroyItem(); 
}

void APaperInteraction_Item::BeginPlay()
{	
}

void APaperInteraction_Item::Interaction(ASCHCharacter* Character)
{

}
void APaperInteraction_Item::Toggle(class ASCHPlayerController* PC)
{
	if (IsOpen) Close(PC);
	else Open(PC);
}
void APaperInteraction_Item::Open(ASCHPlayerController* PC)
{
	if (!IsOpen)
	{ 
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, FString::Printf(TEXT("InteractionWidget !!")));
		}
		if (!InteractionWidget && InteractionActor)
		{
			InteractionWidget = CreateWidget<UUserWidget>(PC, InteractionActor);
			if (!InteractionWidget) return;
		}
		UGameplayStatics::PlaySoundAtLocation(this, OpenPaperSound, GetActorLocation());

		if (!InteractionWidget->IsInViewport())
		{
			InteractionWidget->AddToViewport(100);
		}

		InteractionWidget->SetVisibility(ESlateVisibility::Visible);
		PC->SetIgnoreLookInput(true); 
		PC->SetIgnoreMoveInput(true);

		FInputModeGameAndUI Mode; 
		Mode.SetWidgetToFocus(InteractionWidget->TakeWidget());
		Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(Mode);
		PC->bShowMouseCursor = true; 
	}
	IsOpen = true; 
}
void APaperInteraction_Item::Close(ASCHPlayerController* PC)
{
	if (!PC) return;
	if (IsOpen)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ClosePaperSound, GetActorLocation());

		InteractionWidget->SetVisibility(ESlateVisibility::Hidden);
		PC->SetIgnoreLookInput(false);
		PC->SetIgnoreMoveInput(false);
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false; 
	}
	IsOpen = false; 

	if (bSpawnedByInventory)
	{
		if (HasAuthority()) Destroy();
		else SetLifeSpan(0.01f);
	}
}