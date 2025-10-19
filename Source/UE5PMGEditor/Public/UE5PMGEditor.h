// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

/**
 * UE5PMGEditor Module
 * Editor-only functionality for the Procedural Music Generator
 * Provides UI, asset factories, and editor tools
 */
class FUE5PMGEditorModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	/** Register menu extensions */
	void RegisterMenuExtensions();

	/** Unregister menu extensions */
	void UnregisterMenuExtensions();

	/** Handle for registered menu extension */
	TSharedPtr<class FExtender> MenuExtender;
};
