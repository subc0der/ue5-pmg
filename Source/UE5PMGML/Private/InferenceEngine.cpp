// Copyright Epic Games, Inc. All Rights Reserved.

#include "InferenceEngine.h"
#include "ONNXModelLoader.h"
#include "TextTokenizer.h"

UInferenceEngine::UInferenceEngine()
{
	// Constructor
}

bool UInferenceEngine::Initialize(const FString& ModelPath, const FString& VocabPath)
{
	UE_LOG(LogTemp, Log, TEXT("InferenceEngine: Initializing..."));

	// Create model loader
	ModelLoader = NewObject<UONNXModelLoader>(this);
	if (!ModelLoader || !ModelLoader->LoadModel(ModelPath))
	{
		UE_LOG(LogTemp, Error, TEXT("InferenceEngine: Failed to load model"));
		return false;
	}

	// Create tokenizer
	Tokenizer = NewObject<UTextTokenizer>(this);
	if (!Tokenizer || !Tokenizer->Initialize(VocabPath))
	{
		UE_LOG(LogTemp, Error, TEXT("InferenceEngine: Failed to initialize tokenizer"));
		return false;
	}

	bIsInitialized = true;
	UE_LOG(LogTemp, Log, TEXT("InferenceEngine: Initialization complete"));
	return true;
}

bool UInferenceEngine::GenerateAudio(const FString& Prompt, float Duration, TArray<float>& OutAudioData)
{
	if (!bIsInitialized)
	{
		UE_LOG(LogTemp, Error, TEXT("InferenceEngine: Not initialized"));
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("InferenceEngine: Generating audio for prompt: %s"), *Prompt);

	double StartTime = FPlatformTime::Seconds();

	// Step 1: Preprocess prompt into input tensor
	TArray<float> InputTensor;
	if (!PreprocessPrompt(Prompt, InputTensor))
	{
		UE_LOG(LogTemp, Error, TEXT("InferenceEngine: Failed to preprocess prompt"));
		return false;
	}

	// Step 2: Run model inference
	TArray<float> ModelOutput;
	if (!ModelLoader->RunInference(InputTensor, ModelOutput))
	{
		UE_LOG(LogTemp, Error, TEXT("InferenceEngine: Inference failed"));
		return false;
	}

	// Step 3: Postprocess output into audio samples
	if (!PostprocessOutput(ModelOutput, Duration, OutAudioData))
	{
		UE_LOG(LogTemp, Error, TEXT("InferenceEngine: Failed to postprocess output"));
		return false;
	}

	// Update performance stats
	double InferenceTime = FPlatformTime::Seconds() - StartTime;
	UpdatePerformanceStats(InferenceTime);

	UE_LOG(LogTemp, Log, TEXT("InferenceEngine: Generated %d audio samples in %.2f seconds"),
		OutAudioData.Num(), InferenceTime);

	return true;
}

FString UInferenceEngine::GetPerformanceStats() const
{
	return FString::Printf(
		TEXT("Inference Count: %d, Average Time: %.2fs, Last Time: %.2fs"),
		PerfStats.InferenceCount,
		PerfStats.AverageInferenceTime,
		PerfStats.LastInferenceTime
	);
}

bool UInferenceEngine::PreprocessPrompt(const FString& Prompt, TArray<float>& OutInputTensor)
{
	// Tokenize the prompt
	TArray<int32> TokenIDs;
	if (!Tokenizer->Tokenize(Prompt, TokenIDs, 77)) // Max 77 tokens (common for text encoders)
	{
		return false;
	}

	// Pad or truncate to fixed length if needed
	const int32 FixedLength = 77;
	while (TokenIDs.Num() < FixedLength)
	{
		TokenIDs.Add(0); // Padding token
	}

	// Convert token IDs to float tensor
	OutInputTensor.Reserve(TokenIDs.Num());
	for (int32 TokenID : TokenIDs)
	{
		OutInputTensor.Add(static_cast<float>(TokenID));
	}

	UE_LOG(LogTemp, Log, TEXT("InferenceEngine: Preprocessed prompt into %d element tensor"), OutInputTensor.Num());
	return true;
}

bool UInferenceEngine::PostprocessOutput(const TArray<float>& ModelOutput, float Duration, TArray<float>& OutAudioData)
{
	// The model output should be audio samples
	// May need normalization, resampling, or format conversion

	OutAudioData = ModelOutput;

	// Normalize audio to [-1, 1] range
	float MaxAbs = 0.0f;
	for (float Sample : OutAudioData)
	{
		MaxAbs = FMath::Max(MaxAbs, FMath::Abs(Sample));
	}

	if (MaxAbs > 0.0f)
	{
		for (float& Sample : OutAudioData)
		{
			Sample /= MaxAbs;
		}
	}

	UE_LOG(LogTemp, Log, TEXT("InferenceEngine: Postprocessed %d audio samples"), OutAudioData.Num());
	return true;
}

void UInferenceEngine::UpdatePerformanceStats(double InferenceTime)
{
	PerfStats.InferenceCount++;
	PerfStats.TotalInferenceTime += InferenceTime;
	PerfStats.LastInferenceTime = InferenceTime;
	PerfStats.AverageInferenceTime = PerfStats.TotalInferenceTime / PerfStats.InferenceCount;
}
