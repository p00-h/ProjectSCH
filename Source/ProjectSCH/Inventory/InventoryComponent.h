#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Containers/Map.h"
#include "Engine/DataTable.h"
#include "Delegates/DelegateCombinations.h" 
#include "InventoryComponent.generated.h"

class ABaseItem; 

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryUpdated);

USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY() 

	//ItemID를 통해 DataTable에 접근 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory Slot")
	FName ItemID = {};
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory Slot")
	int32 ItemCount = 0; 
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();

	//아이템 슬롯을 관리하기 위한 배열  
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FInventorySlot> Items; 
	
	//인벤토리 칸 수 
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 InventorySize = 15; 

	//인벤토리 시각화 위젯 
	UPROPERTY(BlueprintReadOnly, Category = "Inventory|UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;
	
	//위젯을 선택 , 생성한 위젯을 담는 변수 
	UPROPERTY(BlueprintReadOnly, Category = "Inventory|UI")
	UUserWidget* InventoryWidget; 

	//데이터 테이블 저장 변수 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory|Data")
	UDataTable* ItemDataTable; 

public:
	UPROPERTY(BlueprintAssignable, BlueprintCallable ,Category="Inventory")
	FOnInventoryUpdated OnInventoryUpdated;

	UFUNCTION()
	void AddItem(FName ItemID);
	UFUNCTION(BlueprintCallable)
	void UseItem(int32 SlotIndex);
	//UFUNCTION()
	//void DropItem(int32 SlotIndex); 
	UFUNCTION(BlueprintPure, Category = "Inventory")
	FInventorySlot GetSlot(int32 Index) const;
public:
	//복구 위한 맵 반환 
	UFUNCTION(BlueprintPure)
	TArray<FInventorySlot> GetSnapshot() const;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UAnimMontage> P_RaiseMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anim|Gun")
	UAnimMontage* G_RaiseMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* EquipSFX;
protected:
	virtual void BeginPlay() override;
};
