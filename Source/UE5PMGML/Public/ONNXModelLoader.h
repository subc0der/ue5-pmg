// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ONNXModelLoader.generated.h"

/**
 * ONNX Model Loader
 * Handles loading and managing ONNX models for music generation
 */
UCLASS(BlueprintType)
class UE5PMGML_API UONNXModelLoader : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Load an ONNX model from file
	 * @param ModelPath Path to the .onnx model file
	 * @return True if loading succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool LoadModel(const FString& ModelPath);

	/**
	 * Unload the currently loaded model
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	void UnloadModel();

	/**
	 * Check if a model is currently loaded
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|ML")
	bool IsModelLoaded() const { return bIsLoaded; }

	/**
	 * Get information about the loaded model
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|ML")
	FString GetModelInfo() const;

	/**
	 * Run inference on the loaded model
	 * @param InputTensor Input tensor data
	 * @param OutputTensor Output tensor data (populated by inference)
	 * @return True if inference succeeded
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|ML")
	bool RunInference(const TArray<float>& InputTensor, TArray<float>& OutputTensor);

protected:
	/** Whether a model is currently loaded */
	UPROPERTY()
	bool bIsLoaded = false;

	/** Path to the loaded model */
	UPROPERTY()
	FString LoadedModelPath;

	/** Neural network object (UE5's NNI module) */
	UPROPERTY()
	class UNeuralNetwork* NeuralNetwork = nullptr;

	/**
	 * Validate model inputs and outputs
	 */
	bool ValidateModel();
};
