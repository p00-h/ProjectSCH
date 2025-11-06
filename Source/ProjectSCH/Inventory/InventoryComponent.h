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

	//ItemID�� ���� DataTable�� ���� 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory Slot")
	FName ItemID;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory Slot")
	int32 ItemCount = 0; 
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();

	//������ ������ �����ϱ� ���� �迭  
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FInventorySlot> Items; 
	
	//�κ��丮 ĭ �� 
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	int32 InventorySize = 15; 

	//�κ��丮 �ð�ȭ ���� 
	UPROPERTY(BlueprintReadOnly, Category = "Inventory|UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;
	
	//������ ���� , ������ ������ ��� ���� 
	UPROPERTY(BlueprintReadOnly, Category = "Inventory|UI")
	UUserWidget* InventoryWidget; 

	//������ ���̺� ���� ���� 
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

	//���� ���� �� ��ȯ 
	UFUNCTION(BlueprintPure)
	TArray<FInventorySlot> GetSnapshot() const;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anim|Gun")
	TObjectPtr<UAnimMontage> P_RaiseMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Anim|Gun")
	UAnimMontage* G_RaiseMontage;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sound")
	USoundBase* EquipSFX;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(FName ItemID);
	
protected:
	virtual void BeginPlay() override;
};
