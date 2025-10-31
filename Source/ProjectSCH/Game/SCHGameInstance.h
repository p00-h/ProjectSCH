#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Data/PlayerSnapshop.h"
#include "SCHGameInstance.generated.h"

class ASCHCharacter; 
UCLASS()
class PROJECTSCH_API USCHGameInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	USCHGameInstance(); 
	
	UPROPERTY()
	FPlayerSnapshot Saved; 
	UPROPERTY()
	bool bHasSaved = false; 

public:
	UFUNCTION(BlueprintCallable, Category="Persist")
	void SaveFromCharacter(ASCHCharacter* Character);
	UFUNCTION(BlueprintCallable, Category = "Persist")
	void LoadIntoCharacter(ASCHCharacter* Character);
	UFUNCTION(BlueprintCallable, Category = "Persist")
	void ClearSaved();
};
