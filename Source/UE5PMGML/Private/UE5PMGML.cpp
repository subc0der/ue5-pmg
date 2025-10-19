// Copyright Epic Games, Inc. All Rights Reserved.

#include "UE5PMGML.h"

#define LOCTEXT_NAMESPACE "FUE5PMGMLModule"

void FUE5PMGMLModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Log, TEXT("UE5PMGML: Module starting up"));

	// Initialize ML/ONNX runtime if needed
}

void FUE5PMGMLModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UE_LOG(LogTemp, Log, TEXT("UE5PMGML: Module shutting down"));

	// Cleanup ML resources
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUE5PMGMLModule, UE5PMGML)
