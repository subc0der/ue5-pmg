// Copyright Epic Games, Inc. All Rights Reserved.

#include "PMGBlueprintLibrary.h"
#include "MusicGenerator.h"
#include "Sound/SoundWave.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

USoundWave* UPMGBlueprintLibrary::GenerateMusicSimple(UObject* WorldContextObject, const FString& Prompt, float Duration)
{
	UE_LOG(LogTemp, Log, TEXT("PMGBlueprintLibrary: GenerateMusicSimple called with prompt: %s"), *Prompt);

	// Create default parameters
	FPMGGenerationParams Params;
	Params.Prompt = Prompt;
	Params.Duration = Duration;
	Params.QualityPreset = EPMGQualityPreset::Medium;

	// Generate music
	FPMGGenerationResult Result = GenerateMusicAdvanced(WorldContextObject, Params);

	if (Result.bSuccess)
	{
		return Result.GeneratedSound;
	}

	UE_LOG(LogTemp, Warning, TEXT("PMGBlueprintLibrary: Music generation failed: %s"), *Result.ErrorMessage);
	return nullptr;
}

FPMGGenerationResult UPMGBlueprintLibrary::GenerateMusicAdvanced(UObject* WorldContextObject, const FPMGGenerationParams& Params)
{
	FPMGGenerationResult Result;

	// Get music generator instance
	UMusicGenerator* Generator = GetMusicGenerator(WorldContextObject);

	if (!Generator)
	{
		Result.bSuccess = false;
		Result.ErrorMessage = TEXT("Failed to get music generator instance");
		return Result;
	}

	// Generate music
	Result = Generator->GenerateMusic(Params);

	return Result;
}

void UPMGBlueprintLibrary::PlayGeneratedMusicAtLocation(UObject* WorldContextObject, USoundWave* SoundWave, FVector Location, float VolumeMultiplier)
{
	if (!SoundWave)
	{
		UE_LOG(LogTemp, Warning, TEXT("PMGBlueprintLibrary: Cannot play null sound wave"));
		return;
	}

	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return;
	}

	UGameplayStatics::PlaySoundAtLocation(World, SoundWave, Location, VolumeMultiplier);
}

bool UPMGBlueprintLibrary::ExportToWAV(USoundWave* SoundWave, const FString& FilePath)
{
	if (!SoundWave)
	{
		UE_LOG(LogTemp, Error, TEXT("PMGBlueprintLibrary: Cannot export null sound wave"));
		return false;
	}

	// TODO: Implement WAV export
	// This would extract the raw audio data from the SoundWave
	// and write it to a WAV file format

	UE_LOG(LogTemp, Warning, TEXT("PMGBlueprintLibrary: ExportToWAV not yet implemented"));
	return false;
}

TArray<FString> UPMGBlueprintLibrary::GetAvailableModels()
{
	TArray<FString> Models;

	// TODO: Scan the Content/Models directory for .onnx files
	// For now, return some placeholder model names

	Models.Add(TEXT("musicgen_small"));
	Models.Add(TEXT("musicgen_medium"));
	Models.Add(TEXT("musicgen_large"));

	return Models;
}

bool UPMGBlueprintLibrary::IsPMGReady()
{
	// TODO: Check if the system is initialized
	// - Model loaded
	// - Inference engine ready
	// - All dependencies available

	return false; // Placeholder
}

FPMGGenerationParams UPMGBlueprintLibrary::MakeDefaultGenerationParams()
{
	FPMGGenerationParams Params;
	Params.Prompt = TEXT("Ambient background music");
	Params.Duration = 30.0f;
	Params.QualityPreset = EPMGQualityPreset::Medium;
	Params.Temperature = 1.0f;
	Params.TopK = 250;
	Params.TopP = 0.9f;
	Params.Seed = 0;

	return Params;
}

void UPMGBlueprintLibrary::ApplyFadeToSound(USoundWave* SoundWave, float FadeInDuration, float FadeOutDuration)
{
	if (!SoundWave)
	{
		UE_LOG(LogTemp, Warning, TEXT("PMGBlueprintLibrary: Cannot apply fade to null sound wave"));
		return;
	}

	// TODO: Modify the SoundWave's audio data to apply fade in/out
	// This would require accessing the raw audio buffer and applying the fade curves

	UE_LOG(LogTemp, Warning, TEXT("PMGBlueprintLibrary: ApplyFadeToSound not yet implemented"));
}

UMusicGenerator* UPMGBlueprintLibrary::GetMusicGenerator(UObject* WorldContextObject)
{
	// TODO: Implement proper singleton or subsystem pattern
	// For now, create a new instance (not ideal for production)

	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
	if (!World)
	{
		return nullptr;
	}

	// In production, this should be a game instance subsystem or similar
	UMusicGenerator* Generator = NewObject<UMusicGenerator>();

	// Initialize with default model path
	FString DefaultModelPath = FPaths::ProjectContentDir() / TEXT("Models/musicgen_small.onnx");
	Generator->Initialize(DefaultModelPath);

	return Generator;
}
