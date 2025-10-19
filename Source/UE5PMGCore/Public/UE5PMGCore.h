// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * UE5PMGCore Module
 * Core module for Procedural Music Generator
 * Handles music generation, audio processing, and adaptive music systems
 */
class FUE5PMGCoreModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
