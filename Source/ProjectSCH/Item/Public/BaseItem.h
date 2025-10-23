#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemInterface.h"
#include "Character/SCHCharacter.h"
#include "BaseItem.generated.h"

class UStaticMeshComponent; 
class USphereComponent;

UCLASS()
class PROJECTSCH_API ABaseItem : public AActor, public IItemInterface
{
	GENERATED_BODY()
	
public:
	
	ABaseItem(); 

	virtual FName GetItemType() const override;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item")
	FName ItemType;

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

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category="Item Component")
	USceneComponent* Scene; 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item Component")
	USphereComponent* Collision;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item Component")
	UStaticMeshComponent* StaticMesh; 

};
