// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "PMGTypes.h"
#include "AdaptiveMusic.generated.h"

/**
 * Adaptive music system
 * Manages dynamic music transitions based on game state
 */
UCLASS(BlueprintType)
class UE5PMGCORE_API UAdaptiveMusic : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Set the current intensity level
	 * Triggers smooth transition to appropriate music
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void SetIntensityLevel(EPMGIntensityLevel NewLevel);

	/**
	 * Get current intensity level
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|Adaptive")
	EPMGIntensityLevel GetCurrentIntensity() const { return CurrentIntensity; }

	/**
	 * Set crossfade duration for transitions
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void SetCrossfadeDuration(float Duration) { CrossfadeDuration = Duration; }

	/**
	 * Register a music layer for an intensity level
	 * @param Level Intensity level this music represents
	 * @param SoundWave The music to play at this level
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void RegisterMusicLayer(EPMGIntensityLevel Level, class USoundWave* SoundWave);

	/**
	 * Start the adaptive music system
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void Start(class UWorld* World);

	/**
	 * Stop the adaptive music system
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void Stop();

protected:
	/** Current intensity level */
	UPROPERTY()
	EPMGIntensityLevel CurrentIntensity = EPMGIntensityLevel::Medium;

	/** Duration of crossfade transitions */
	UPROPERTY()
	float CrossfadeDuration = 2.0f;

	/** Map of intensity levels to music layers */
	UPROPERTY()
	TMap<EPMGIntensityLevel, class USoundWave*> MusicLayers;

	/** Currently playing audio component */
	UPROPERTY()
	class UAudioComponent* CurrentAudioComponent = nullptr;

	/**
	 * Perform crossfade between two audio sources
	 */
	void PerformCrossfade(EPMGIntensityLevel FromLevel, EPMGIntensityLevel ToLevel);
};
