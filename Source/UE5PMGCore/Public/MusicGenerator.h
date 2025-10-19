// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PMGTypes.h"
#include "MusicGenerator.generated.h"

/**
 * Core music generation class
 * Handles AI model inference and music generation from text prompts
 */
UCLASS(BlueprintType)
class UE5PMGCORE_API UMusicGenerator : public UObject
{
	GENERATED_BODY()

public:
	UMusicGenerator();

	/**
	 * Initialize the music generator with a model
	 * @param ModelPath Path to the ONNX model file
	 * @return True if initialization succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Generation")
	bool Initialize(const FString& ModelPath);

	/**
	 * Generate music from a text prompt
	 * @param Params Generation parameters including prompt and settings
	 * @return Generation result with sound wave or error
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Generation")
	FPMGGenerationResult GenerateMusic(const FPMGGenerationParams& Params);

	/**
	 * Check if generator is initialized and ready
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|Generation")
	bool IsInitialized() const { return bIsInitialized; }

	/**
	 * Get the currently loaded model name
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|Generation")
	FString GetModelName() const { return CurrentModelName; }

protected:
	/** Whether the generator is initialized */
	UPROPERTY()
	bool bIsInitialized = false;

	/** Name of currently loaded model */
	UPROPERTY()
	FString CurrentModelName;

	/** Model data handle */
	void* ModelHandle = nullptr;

	/**
	 * Internal method to run model inference
	 */
	bool RunInference(const FString& Prompt, TArray<float>& OutAudioData);

	/**
	 * Convert audio data to USoundWave
	 */
	class USoundWave* CreateSoundWaveFromData(const TArray<float>& AudioData, float Duration);
};
