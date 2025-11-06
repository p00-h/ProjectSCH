#pragma once

#include "CoreMinimal.h"
#include "Item/Public/BaseItem.h"
#include "PaperInteraction_Item.generated.h"

class ASCHPlayerController; 

UCLASS()
class PROJECTSCH_API APaperInteraction_Item : public ABaseItem
{
	GENERATED_BODY()
public:
	APaperInteraction_Item(); 

	virtual void BeginPlay() override; 
	
	UFUNCTION() 
	virtual void OnPickup(ASCHCharacter* Picker) override; 
	UFUNCTION()
	void Interaction(ASCHCharacter* Character); 
	UFUNCTION()
	void Toggle(class ASCHPlayerController* PC);
	UFUNCTION()
	void Open(ASCHPlayerController* PC);
	UFUNCTION()
	void Close(ASCHPlayerController* PC);

	bool IsOpen = false; 


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PaperUI")
	TSubclassOf<UUserWidget> InteractionActor = nullptr;
	UPROPERTY()
	UUserWidget* InteractionWidget = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PaperUI")
	USoundBase* OpenPaperSound; 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "PaperUI")
	USoundBase* ClosePaperSound;

	bool bSpawnedByInventory = false;
};
