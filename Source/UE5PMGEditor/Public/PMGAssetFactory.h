// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "PMGAssetFactory.generated.h"

/**
 * Factory for creating PMG configuration assets
 */
UCLASS()
class UE5PMGEDITOR_API UPMGAssetFactory : public UFactory
{
	GENERATED_BODY()

public:
	UPMGAssetFactory();

	// UFactory interface
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
	virtual bool ShouldShowInNewMenu() const override { return true; }
	// End of UFactory interface
};
