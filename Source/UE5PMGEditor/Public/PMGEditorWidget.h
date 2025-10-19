// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "PMGTypes.h"

/**
 * Slate widget for music generation in the editor
 * Provides UI for prompt input and generation controls
 */
class SPMGEditorWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SPMGEditorWidget) {}
	SLATE_END_ARGS()

	/** Construct this widget */
	void Construct(const FArguments& InArgs);

private:
	/** Current generation parameters */
	FPMGGenerationParams CurrentParams;

	/** Prompt text box */
	TSharedPtr<class SMultiLineEditableTextBox> PromptTextBox;

	/** Duration slider */
	TSharedPtr<class SSpinBox<float>> DurationSpinBox;

	/** Quality preset combo box */
	TSharedPtr<class SComboBox<TSharedPtr<FString>>> QualityComboBox;

	/** Generate button */
	TSharedPtr<class SButton> GenerateButton;

	/** Progress bar */
	TSharedPtr<class SProgressBar> ProgressBar;

	/** Handle generate button clicked */
	FReply OnGenerateClicked();

	/** Handle prompt text changed */
	void OnPromptTextChanged(const FText& NewText);

	/** Handle duration changed */
	void OnDurationChanged(float NewValue);

	/** Handle quality preset changed */
	void OnQualityChanged(TSharedPtr<FString> NewSelection, ESelectInfo::Type SelectInfo);

	/** Get current generation progress */
	TOptional<float> GetGenerationProgress() const;

	/** Whether generate button is enabled */
	bool IsGenerateEnabled() const;
};
