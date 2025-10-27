#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inventory.generated.h"

class ABaseItem; 

UCLASS()
class PROJECTSCH_API AInventory : public AActor
{
	GENERATED_BODY()
	
public:	
	AInventory();
	TArray<ABaseItem*> Items; 
protected:
	virtual void BeginPlay() override;

	void AddItem(ABaseItem* item);

};
