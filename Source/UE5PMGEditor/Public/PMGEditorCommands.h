// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/Commands.h"
#include "EditorStyleSet.h"

/**
 * Editor commands for PMG plugin
 * Defines keyboard shortcuts and menu actions
 */
class FPMGEditorCommands : public TCommands<FPMGEditorCommands>
{
public:
	FPMGEditorCommands()
		: TCommands<FPMGEditorCommands>(
			TEXT("UE5PMG"),
			NSLOCTEXT("Contexts", "UE5PMG", "UE5 Procedural Music Generator"),
			NAME_None,
			FEditorStyle::GetStyleSetName())
	{
	}

	// TCommands interface
	virtual void RegisterCommands() override;
	// End of TCommands interface

public:
	/** Open the PMG music generation window */
	TSharedPtr<FUICommandInfo> OpenMusicGenerator;

	/** Generate music from selected prompts */
	TSharedPtr<FUICommandInfo> GenerateMusic;
};
