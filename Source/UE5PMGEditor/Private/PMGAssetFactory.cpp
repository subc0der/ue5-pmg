// Copyright Epic Games, Inc. All Rights Reserved.

#include "PMGAssetFactory.h"

UPMGAssetFactory::UPMGAssetFactory()
{
	// Configure factory
	bCreateNew = true;
	bEditAfterNew = true;

	// TODO: Set supported class when PMG configuration asset is implemented
	// SupportedClass = UPMGConfiguration::StaticClass();
}

UObject* UPMGAssetFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	// TODO: Create new PMG configuration asset
	// For now, return nullptr until asset class is implemented

	UE_LOG(LogTemp, Log, TEXT("PMGAssetFactory: Creating new PMG asset"));

	return nullptr;
}
