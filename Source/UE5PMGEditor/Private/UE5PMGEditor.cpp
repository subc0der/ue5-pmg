// Copyright Epic Games, Inc. All Rights Reserved.

#include "UE5PMGEditor.h"
#include "PMGEditorCommands.h"
#include "LevelEditor.h"
#include "ToolMenus.h"

#define LOCTEXT_NAMESPACE "FUE5PMGEditorModule"

void FUE5PMGEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Log, TEXT("UE5PMGEditor: Module starting up"));

	// Register commands
	FPMGEditorCommands::Register();

	// Register menu extensions
	RegisterMenuExtensions();
}

void FUE5PMGEditorModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UE_LOG(LogTemp, Log, TEXT("UE5PMGEditor: Module shutting down"));

	// Unregister commands
	FPMGEditorCommands::Unregister();

	// Unregister menu extensions
	UnregisterMenuExtensions();
}

void FUE5PMGEditorModule::RegisterMenuExtensions()
{
	// Register menu extensions to add PMG tools to the editor
	UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, [this]()
	{
		FToolMenuOwnerScoped OwnerScoped(this);

		// Add to the Window menu
		UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Window");
		if (Menu)
		{
			FToolMenuSection& Section = Menu->FindOrAddSection("WindowLayout");
			Section.AddMenuEntryWithCommandList(
				FPMGEditorCommands::Get().OpenMusicGenerator,
				nullptr,
				LOCTEXT("PMGMenu", "Procedural Music Generator"),
				LOCTEXT("PMGMenuTooltip", "Open the Procedural Music Generator window")
			);
		}
	}));

	UE_LOG(LogTemp, Log, TEXT("UE5PMGEditor: Menu extensions registered"));
}

void FUE5PMGEditorModule::UnregisterMenuExtensions()
{
	// Cleanup on module shutdown
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUE5PMGEditorModule, UE5PMGEditor)
