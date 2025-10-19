// Copyright Epic Games, Inc. All Rights Reserved.

#include "PMGEditorWidget.h"
#include "Widgets/Input/SMultiLineEditableTextBox.h"
#include "Widgets/Input/SSpinBox.h"
#include "Widgets/Input/SComboBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "EditorStyleSet.h"

#define LOCTEXT_NAMESPACE "PMGEditorWidget"

void SPMGEditorWidget::Construct(const FArguments& InArgs)
{
	// Initialize default parameters
	CurrentParams.Prompt = TEXT("Epic orchestral battle music");
	CurrentParams.Duration = 30.0f;
	CurrentParams.QualityPreset = EPMGQualityPreset::Medium;

	// Build the widget layout
	ChildSlot
	[
		SNew(SScrollBox)
		+ SScrollBox::Slot()
		.Padding(10.0f)
		[
			SNew(SVerticalBox)

			// Title
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0, 0, 0, 10)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("Title", "Procedural Music Generator"))
				.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
			]

			// Prompt input
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0, 0, 0, 10)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(STextBlock)
					.Text(LOCTEXT("PromptLabel", "Music Description:"))
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				.Padding(0, 5, 0, 0)
				[
					SAssignNew(PromptTextBox, SMultiLineEditableTextBox)
					.Text(FText::FromString(CurrentParams.Prompt))
					.OnTextChanged(this, &SPMGEditorWidget::OnPromptTextChanged)
					.HintText(LOCTEXT("PromptHint", "Describe the music you want to generate..."))
				]
			]

			// Duration slider
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0, 0, 0, 10)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				[
					SNew(STextBlock)
					.Text(LOCTEXT("DurationLabel", "Duration (seconds):"))
					.MinDesiredWidth(150)
				]
				+ SHorizontalBox::Slot()
				.FillWidth(1.0f)
				[
					SAssignNew(DurationSpinBox, SSpinBox<float>)
					.MinValue(1.0f)
					.MaxValue(300.0f)
					.Value(CurrentParams.Duration)
					.OnValueChanged(this, &SPMGEditorWidget::OnDurationChanged)
				]
			]

			// Generate button
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0, 10, 0, 0)
			[
				SAssignNew(GenerateButton, SButton)
				.Text(LOCTEXT("GenerateButton", "Generate Music"))
				.OnClicked(this, &SPMGEditorWidget::OnGenerateClicked)
				.IsEnabled(this, &SPMGEditorWidget::IsGenerateEnabled)
				.HAlign(HAlign_Center)
			]

			// Progress bar
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0, 10, 0, 0)
			[
				SAssignNew(ProgressBar, SProgressBar)
				.Percent(this, &SPMGEditorWidget::GetGenerationProgress)
			]
		]
	];
}

FReply SPMGEditorWidget::OnGenerateClicked()
{
	UE_LOG(LogTemp, Log, TEXT("PMGEditorWidget: Generate button clicked"));

	// TODO: Implement actual music generation
	// 1. Get MusicGenerator instance
	// 2. Call GenerateMusic with CurrentParams
	// 3. Update progress bar
	// 4. Display result or error

	return FReply::Handled();
}

void SPMGEditorWidget::OnPromptTextChanged(const FText& NewText)
{
	CurrentParams.Prompt = NewText.ToString();
}

void SPMGEditorWidget::OnDurationChanged(float NewValue)
{
	CurrentParams.Duration = NewValue;
}

void SPMGEditorWidget::OnQualityChanged(TSharedPtr<FString> NewSelection, ESelectInfo::Type SelectInfo)
{
	// TODO: Update quality preset based on selection
}

TOptional<float> SPMGEditorWidget::GetGenerationProgress() const
{
	// TODO: Return actual progress from music generator
	return TOptional<float>();
}

bool SPMGEditorWidget::IsGenerateEnabled() const
{
	// Enable if prompt is not empty
	return !CurrentParams.Prompt.IsEmpty();
}

#undef LOCTEXT_NAMESPACE
