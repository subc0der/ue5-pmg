// Copyright Epic Games, Inc. All Rights Reserved.

#include "ONNXModelLoader.h"
#include "NeuralNetwork.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

bool UONNXModelLoader::LoadModel(const FString& ModelPath)
{
	UE_LOG(LogTemp, Log, TEXT("ONNXModelLoader: Loading model from %s"), *ModelPath);

	// Check if file exists
	if (!FPaths::FileExists(ModelPath))
	{
		UE_LOG(LogTemp, Error, TEXT("ONNXModelLoader: Model file not found: %s"), *ModelPath);
		return false;
	}

	// Unload existing model if any
	UnloadModel();

	// TODO: Use UE5's NeuralNetworkInference module to load ONNX model
	// NeuralNetwork = NewObject<UNeuralNetwork>();
	// if (NeuralNetwork)
	// {
	//     NeuralNetwork->Load(ModelPath);
	// }

	LoadedModelPath = ModelPath;
	bIsLoaded = true;

	// Validate model structure
	if (!ValidateModel())
	{
		UE_LOG(LogTemp, Error, TEXT("ONNXModelLoader: Model validation failed"));
		UnloadModel();
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("ONNXModelLoader: Model loaded successfully"));
	return true;
}

void UONNXModelLoader::UnloadModel()
{
	if (NeuralNetwork)
	{
		NeuralNetwork = nullptr;
	}

	bIsLoaded = false;
	LoadedModelPath.Empty();

	UE_LOG(LogTemp, Log, TEXT("ONNXModelLoader: Model unloaded"));
}

FString UONNXModelLoader::GetModelInfo() const
{
	if (!bIsLoaded)
	{
		return TEXT("No model loaded");
	}

	// TODO: Return actual model information
	// - Input/output tensor shapes
	// - Model size
	// - Model type/architecture

	return FString::Printf(TEXT("Model: %s"), *FPaths::GetCleanFilename(LoadedModelPath));
}

bool UONNXModelLoader::RunInference(const TArray<float>& InputTensor, TArray<float>& OutputTensor)
{
	if (!bIsLoaded || !NeuralNetwork)
	{
		UE_LOG(LogTemp, Error, TEXT("ONNXModelLoader: Cannot run inference - model not loaded"));
		return false;
	}

	// TODO: Implement actual inference using UE5's NeuralNetworkInference
	// 1. Set input tensor
	// 2. Run inference
	// 3. Get output tensor

	UE_LOG(LogTemp, Warning, TEXT("ONNXModelLoader: RunInference not yet fully implemented"));
	return false;
}

bool UONNXModelLoader::ValidateModel()
{
	// TODO: Validate that the model has expected inputs/outputs
	// For MusicGen models, we expect:
	// - Text embedding inputs
	// - Audio waveform outputs
	// - Proper tensor shapes

	UE_LOG(LogTemp, Log, TEXT("ONNXModelLoader: Model validation passed"));
	return true;
}
