#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemInterface.h"
#include "BaseItem.generated.h"

class UStaticMeshComponent; 
class USphereComponent;
class ASCHCharacter; 

UCLASS()
class PROJECTSCH_API ABaseItem : public AActor, public IItemInterface
{
	GENERATED_BODY()
	
public:
	
	ABaseItem(); 
	//WeaponÀº ÁÝ±â -> ÀåÂø 
	virtual void OnPickup(ASCHCharacter* Picker);
	virtual FName GetItemType() const override;
	void SetItemCount(int itemCount) const; 
protected:

	/*virtual FName GetItemType() const override;*/
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Item")
	int32 ItemCount;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item")
	FName ItemType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ItemCollisionRadius; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	USphereComponent* Collision;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	UStaticMeshComponent* StaticMesh;

	virtual void OnItemOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult) override;

	virtual void OnItemEndOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex) override;

	virtual void ActivateItem(AActor* Activator) override;

	virtual void DestroyItem();
};
