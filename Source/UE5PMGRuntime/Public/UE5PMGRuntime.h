// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * UE5PMGRuntime Module
 * Runtime module providing Blueprint-accessible functionality
 * Includes Blueprint library and runtime components
 */
class FUE5PMGRuntimeModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
