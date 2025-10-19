// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "PMGTypes.generated.h"

/**
 * Generation quality presets
 */
UENUM(BlueprintType)
enum class EPMGQualityPreset : uint8
{
	Low UMETA(DisplayName = "Low Quality (Fast)"),
	Medium UMETA(DisplayName = "Medium Quality (Balanced)"),
	High UMETA(DisplayName = "High Quality (Slow)"),
	Custom UMETA(DisplayName = "Custom Parameters")
};

/**
 * Music generation parameters
 */
USTRUCT(BlueprintType)
struct FPMGGenerationParams
{
	GENERATED_BODY()

	/** The text prompt describing the desired music */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
	FString Prompt;

	/** Duration of generated music in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation", meta = (ClampMin = "1.0", ClampMax = "300.0"))
	float Duration = 30.0f;

	/** Quality preset to use */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
	EPMGQualityPreset QualityPreset = EPMGQualityPreset::Medium;

	/** Temperature for sampling (higher = more random) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float Temperature = 1.0f;

	/** Top-k sampling parameter */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced", meta = (ClampMin = "0", ClampMax = "500"))
	int32 TopK = 250;

	/** Top-p (nucleus) sampling parameter */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float TopP = 0.9f;

	/** Random seed for reproducibility (0 = random) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Advanced")
	int32 Seed = 0;
};

/**
 * Adaptive music intensity levels
 */
UENUM(BlueprintType)
enum class EPMGIntensityLevel : uint8
{
	Calm UMETA(DisplayName = "Calm"),
	Low UMETA(DisplayName = "Low Intensity"),
	Medium UMETA(DisplayName = "Medium Intensity"),
	High UMETA(DisplayName = "High Intensity"),
	Extreme UMETA(DisplayName = "Extreme Intensity")
};

/**
 * Music generation result
 */
USTRUCT(BlueprintType)
struct FPMGGenerationResult
{
	GENERATED_BODY()

	/** Whether generation was successful */
	UPROPERTY(BlueprintReadOnly, Category = "Result")
	bool bSuccess = false;

	/** Generated sound wave asset */
	UPROPERTY(BlueprintReadOnly, Category = "Result")
	class USoundWave* GeneratedSound = nullptr;

	/** Error message if generation failed */
	UPROPERTY(BlueprintReadOnly, Category = "Result")
	FString ErrorMessage;

	/** Time taken to generate in seconds */
	UPROPERTY(BlueprintReadOnly, Category = "Result")
	float GenerationTime = 0.0f;
};
