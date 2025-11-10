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

	UPROPERTY(BlueprintReadWrite, Category="Progress")
	bool bPowerActivated = false;

	UPROPERTY(BlueprintReadWrite, Category="Progress")
	bool bDoorUnlocked = false;
	
	//플레이어 상태를 저장 
	UFUNCTION(BlueprintCallable, Category="Persist")
	void SaveFromCharacter(ASCHCharacter* Character);
	//GameInstance -> Next Level Character에 이전 상태 전달 
	UFUNCTION(BlueprintCallable, Category = "Persist")
	void LoadIntoCharacter(ASCHCharacter* Character);
	//플레이어 상태 초기화 
	UFUNCTION(BlueprintCallable, Category = "Persist")
	void ClearSaved();

	UPROPERTY(BlueprintReadWrite, Category="LevelTransition")
	FName DefaultSpawnTag = FName(TEXT("DefaultSpawn"));
	
	UPROPERTY(BlueprintReadWrite, Category="LevelTransition")
	FName NextSpawnTag;
};
