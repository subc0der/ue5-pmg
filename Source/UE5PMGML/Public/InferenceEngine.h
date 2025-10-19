// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "InferenceEngine.generated.h"

/**
 * Inference Engine
 * High-level interface for running ML model inference
 * Combines tokenization, model execution, and post-processing
 */
UCLASS(BlueprintType)
class UE5PMGML_API UInferenceEngine : public UObject
{
	GENERATED_BODY()

public:
	UInferenceEngine();

	/**
	 * Initialize the inference engine
	 * @param ModelPath Path to ONNX model file
	 * @param VocabPath Path to vocabulary file
	 * @return True if initialization succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool Initialize(const FString& ModelPath, const FString& VocabPath);

	/**
	 * Generate audio from text prompt
	 * @param Prompt Text description of desired music
	 * @param Duration Target duration in seconds
	 * @param OutAudioData Generated audio samples
	 * @return True if generation succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool GenerateAudio(const FString& Prompt, float Duration, TArray<float>& OutAudioData);

	/**
	 * Check if engine is ready for inference
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|ML")
	bool IsReady() const { return bIsInitialized; }

	/**
	 * Get performance statistics
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|ML")
	FString GetPerformanceStats() const;

protected:
	/** Whether engine is initialized */
	UPROPERTY()
	bool bIsInitialized = false;

	/** Model loader instance */
	UPROPERTY()
	class UONNXModelLoader* ModelLoader = nullptr;

	/** Text tokenizer instance */
	UPROPERTY()
	class UTextTokenizer* Tokenizer = nullptr;

	/** Performance tracking */
	struct FPerformanceStats
	{
		double TotalInferenceTime = 0.0;
		int32 InferenceCount = 0;
		double AverageInferenceTime = 0.0;
		double LastInferenceTime = 0.0;
	};

	FPerformanceStats PerfStats;

	/**
	 * Preprocess input prompt
	 */
	bool PreprocessPrompt(const FString& Prompt, TArray<float>& OutInputTensor);

	/**
	 * Postprocess model output into audio samples
	 */
	bool PostprocessOutput(const TArray<float>& ModelOutput, float Duration, TArray<float>& OutAudioData);

	/**
	 * Update performance statistics
	 */
	void UpdatePerformanceStats(double InferenceTime);
};
