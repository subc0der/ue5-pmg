// Copyright Epic Games, Inc. All Rights Reserved.

#include "UE5PMGCore.h"

#define LOCTEXT_NAMESPACE "FUE5PMGCoreModule"

void FUE5PMGCoreModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Log, TEXT("UE5PMGCore: Module starting up"));
}

void FUE5PMGCoreModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UE_LOG(LogTemp, Log, TEXT("UE5PMGCore: Module shutting down"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUE5PMGCoreModule, UE5PMGCore)
