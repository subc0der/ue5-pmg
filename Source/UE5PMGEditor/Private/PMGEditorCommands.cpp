// Copyright Epic Games, Inc. All Rights Reserved.

#include "PMGEditorCommands.h"

#define LOCTEXT_NAMESPACE "PMGEditorCommands"

void FPMGEditorCommands::RegisterCommands()
{
	UI_COMMAND(OpenMusicGenerator, "Music Generator", "Open the Procedural Music Generator window", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(GenerateMusic, "Generate Music", "Generate music from the current prompt", EUserInterfaceActionType::Button, FInputChord(EKeys::G, EModifierKey::Control));
}

#undef LOCTEXT_NAMESPACE
