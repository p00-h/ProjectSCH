#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Containers/Map.h"
#include "InventoryComponent.generated.h"

class ABaseItem; 

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSCH_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();
	TMap<FName, int> Inventory;
	int32 ItemCount;
	void AddItem(const FName& item);

	//복구 위한 맵 반환 
	UFUNCTION(BlueprintPure)
	TMap<FName, int32> GetSnapshot() const;
protected:
	virtual void BeginPlay() override;
};
