// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * UE5PMGML Module
 * Machine Learning module for ONNX model loading and inference
 * Handles text tokenization, model loading, and inference execution
 */
class FUE5PMGMLModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
