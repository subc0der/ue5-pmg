// Copyright Epic Games, Inc. All Rights Reserved.

#include "UE5PMGRuntime.h"

#define LOCTEXT_NAMESPACE "FUE5PMGRuntimeModule"

void FUE5PMGRuntimeModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Log, TEXT("UE5PMGRuntime: Module starting up"));
}

void FUE5PMGRuntimeModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UE_LOG(LogTemp, Log, TEXT("UE5PMGRuntime: Module shutting down"));
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUE5PMGRuntimeModule, UE5PMGRuntime)
