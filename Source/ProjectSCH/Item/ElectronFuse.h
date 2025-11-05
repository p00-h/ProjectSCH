// Fill out your copyright notice in the Description page of Project Settings.


#pragma once

#include "CoreMinimal.h"
#include "Item/Public/BaseItem.h"
#include "ElectronFuse.generated.h"

UCLASS()
class PROJECTSCH_API AElectronFuse : public ABaseItem
{
	GENERATED_BODY()
	
public:
	AElectronFuse();

protected:
	virtual void ActivateItem(AActor* Activator) override;
};