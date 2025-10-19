// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PMGTypes.h"
#include "PMGBlueprintLibrary.generated.h"

/**
 * Blueprint Function Library for PMG
 * Provides Blueprint-accessible functions for music generation
 */
UCLASS()
class UE5PMGRUNTIME_API UPMGBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Simple music generation function
	 * Generate music from a text prompt with default settings
	 * @param WorldContextObject World context
	 * @param Prompt Text description of desired music
	 * @param Duration Duration in seconds
	 * @return Generated sound wave (nullptr on failure)
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG", meta = (WorldContext = "WorldContextObject"))
	static class USoundWave* GenerateMusicSimple(
		UObject* WorldContextObject,
		const FString& Prompt,
		float Duration = 30.0f
	);

	/**
	 * Advanced music generation with full parameter control
	 * @param WorldContextObject World context
	 * @param Params Complete generation parameters
	 * @return Generation result with sound wave and metadata
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG", meta = (WorldContext = "WorldContextObject"))
	static FPMGGenerationResult GenerateMusicAdvanced(
		UObject* WorldContextObject,
		const FPMGGenerationParams& Params
	);

	/**
	 * Play generated music at location
	 * @param WorldContextObject World context
	 * @param SoundWave The sound to play
	 * @param Location World location to play at
	 * @param VolumeMultiplier Volume multiplier
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG", meta = (WorldContext = "WorldContextObject"))
	static void PlayGeneratedMusicAtLocation(
		UObject* WorldContextObject,
		USoundWave* SoundWave,
		FVector Location,
		float VolumeMultiplier = 1.0f
	);

	/**
	 * Export generated music to WAV file
	 * @param SoundWave The sound to export
	 * @param FilePath Destination file path
	 * @return True if export succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG")
	static bool ExportToWAV(USoundWave* SoundWave, const FString& FilePath);

	/**
	 * Get list of available models
	 * @return Array of model names
	 */
	UFUNCTION(BlueprintPure, Category = "PMG")
	static TArray<FString> GetAvailableModels();

	/**
	 * Check if PMG system is ready for generation
	 * @return True if system is initialized and ready
	 */
	UFUNCTION(BlueprintPure, Category = "PMG")
	static bool IsPMGReady();

	/**
	 * Create default generation parameters
	 * @return Default parameter struct
	 */
	UFUNCTION(BlueprintPure, Category = "PMG")
	static FPMGGenerationParams MakeDefaultGenerationParams();

	/**
	 * Apply audio fade to a sound wave
	 * @param SoundWave Sound to modify
	 * @param FadeInDuration Fade in duration in seconds
	 * @param FadeOutDuration Fade out duration in seconds
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Audio")
	static void ApplyFadeToSound(USoundWave* SoundWave, float FadeInDuration, float FadeOutDuration);

protected:
	/**
	 * Get or create the music generator instance
	 */
	static class UMusicGenerator* GetMusicGenerator(UObject* WorldContextObject);
};
