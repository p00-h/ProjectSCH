#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "ItemData.generated.h"

class ABaseItem; 

USTRUCT(BlueprintType)
struct FItemData : public FTableRowBase
{
	GENERATED_BODY()

	//아이템 ID 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Item Data")
	FName ItemID;

	//유저가 보는 어아탬 아룸 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Data")
	FText ItemName;

	//인벤토리에서 보여질 아이템 썸네일 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Data")
	UTexture2D* Thumbnail;

	//아이템 설계도, 아이템 드롭에서 사용 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Data")
	TSubclassOf<ABaseItem> ItemActorClass; 
};