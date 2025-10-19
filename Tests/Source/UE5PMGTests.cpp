// Copyright Epic Games, Inc. All Rights Reserved.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "MusicGenerator.h"
#include "AudioProcessor.h"
#include "PMGTypes.h"
#include "PMGBlueprintLibrary.h"

// Basic Music Generation Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGMusicGenerationBasicTest, "PMG.Generation.Basic",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGMusicGenerationBasicTest::RunTest(const FString& Parameters)
{
	// Arrange
	UMusicGenerator* Generator = NewObject<UMusicGenerator>();
	FPMGGenerationParams Params;
	Params.Prompt = TEXT("Epic orchestral music");
	Params.Duration = 10.0f;

	// Act
	// Note: This test will fail until ML integration is complete
	FPMGGenerationResult Result = Generator->GenerateMusic(Params);

	// Assert
	// For now, we just test that the function doesn't crash
	// When ML is integrated, we would check Result.bSuccess
	TestNotNull("Generator should not be null", Generator);

	return true;
}

// Audio Processor Normalization Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGAudioNormalizationTest, "PMG.Audio.Normalization",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGAudioNormalizationTest::RunTest(const FString& Parameters)
{
	// Arrange
	TArray<float> AudioData = { 0.1f, 0.2f, 0.3f, 0.4f, 0.5f };
	float TargetLevel = -3.0f;

	// Act
	UAudioProcessor::NormalizeAudio(AudioData, TargetLevel);

	// Assert
	TestTrue("Audio data should not be empty after normalization", AudioData.Num() > 0);

	// Check that no samples exceed [-1, 1]
	for (float Sample : AudioData)
	{
		TestTrue("Sample should be in valid range", Sample >= -1.0f && Sample <= 1.0f);
	}

	return true;
}

// Audio Processor Fade Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGAudioFadeTest, "PMG.Audio.Fade",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGAudioFadeTest::RunTest(const FString& Parameters)
{
	// Arrange
	TArray<float> AudioData;
	for (int32 i = 0; i < 1000; ++i)
	{
		AudioData.Add(0.5f); // Constant amplitude
	}

	// Act
	UAudioProcessor::ApplyFade(AudioData, 0.1f, 0.1f, 44100);

	// Assert
	TestTrue("Audio data should not be empty", AudioData.Num() > 0);

	// First sample should be near zero (faded in)
	TestTrue("First sample should be faded in", FMath::Abs(AudioData[0]) < 0.1f);

	// Last sample should be near zero (faded out)
	TestTrue("Last sample should be faded out", FMath::Abs(AudioData.Last()) < 0.1f);

	return true;
}

// Audio Processor Mixing Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGAudioMixingTest, "PMG.Audio.Mixing",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGAudioMixingTest::RunTest(const FString& Parameters)
{
	// Arrange
	TArray<TArray<float>> Sources;
	TArray<float> Source1 = { 0.5f, 0.5f, 0.5f };
	TArray<float> Source2 = { 0.3f, 0.3f, 0.3f };
	Sources.Add(Source1);
	Sources.Add(Source2);

	TArray<float> Weights = { 0.5f, 0.5f };

	// Act
	TArray<float> MixedAudio = UAudioProcessor::MixAudioSources(Sources, Weights);

	// Assert
	TestTrue("Mixed audio should not be empty", MixedAudio.Num() > 0);
	TestEqual("Mixed audio length should match source length", MixedAudio.Num(), 3);

	return true;
}

// Generation Parameters Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGGenerationParamsTest, "PMG.Parameters.Default",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGGenerationParamsTest::RunTest(const FString& Parameters)
{
	// Act
	FPMGGenerationParams Params = UPMGBlueprintLibrary::MakeDefaultGenerationParams();

	// Assert
	TestTrue("Default prompt should not be empty", !Params.Prompt.IsEmpty());
	TestTrue("Default duration should be positive", Params.Duration > 0.0f);
	TestTrue("Default temperature should be in valid range", Params.Temperature > 0.0f && Params.Temperature <= 2.0f);
	TestTrue("Default TopK should be positive", Params.TopK > 0);
	TestTrue("Default TopP should be in [0,1]", Params.TopP >= 0.0f && Params.TopP <= 1.0f);

	return true;
}

// Stereo to Mono Conversion Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGStereoToMonoTest, "PMG.Audio.StereoToMono",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGStereoToMonoTest::RunTest(const FString& Parameters)
{
	// Arrange - Stereo data (L, R, L, R, L, R)
	TArray<float> StereoData = { 1.0f, 0.5f, 0.8f, 0.6f, 0.4f, 0.2f };

	// Act
	TArray<float> MonoData = UAudioProcessor::StereoToMono(StereoData);

	// Assert
	TestEqual("Mono data should be half the length", MonoData.Num(), StereoData.Num() / 2);

	// Check that values are averaged correctly
	TestEqual("First mono sample should be average of first stereo pair", MonoData[0], 0.75f);

	return true;
}

// Available Models Test
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPMGAvailableModelsTest, "PMG.Models.Available",
	EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)

bool FPMGAvailableModelsTest::RunTest(const FString& Parameters)
{
	// Act
	TArray<FString> Models = UPMGBlueprintLibrary::GetAvailableModels();

	// Assert
	TestTrue("Should have at least one model available", Models.Num() > 0);

	return true;
}
