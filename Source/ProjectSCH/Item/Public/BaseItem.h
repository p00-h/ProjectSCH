#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemInterface.h"
#include "BaseItem.generated.h"

class UStaticMeshComponent; 
class USphereComponent;
class ASCHCharacter; 
class UWidgetComponent;

UCLASS()
class PROJECTSCH_API ABaseItem : public AActor, public IItemInterface
{
	GENERATED_BODY()
	
public:
	
	ABaseItem(); 
	//WeaponÀº ÁÝ±â -> ÀåÂø 
	virtual void OnPickup(ASCHCharacter* Picker);
	virtual FName GetItemID() const override;
	void SetOutLine(bool bEnable);
	virtual float GetUseAmount_Implementation() const { return 0.f; }
	void ShowUI(bool bShow);
	virtual void BeginPlay() override;
protected: 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Item")
	FName ItemID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ItemCollisionRadius; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	USphereComponent* Collision;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	UStaticMeshComponent* StaticMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
	class UWidgetComponent* InteractWidget;
	UPROPERTY(EditDefaultsOnly, Category = "Item|UI")
	TSubclassOf<UUserWidget> InteractWidgetClass;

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
