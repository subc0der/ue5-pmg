// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PMGTypes.h"
#include "AdaptiveMusicComponent.generated.h"

/**
 * Adaptive Music Component
 * Actor component for managing adaptive music in gameplay
 * Automatically transitions music based on gameplay intensity
 */
UCLASS(ClassGroup = (Audio), meta = (BlueprintSpawnableComponent))
class UE5PMGRUNTIME_API UAdaptiveMusicComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAdaptiveMusicComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/**
	 * Set the current music intensity level
	 * @param NewIntensity Target intensity level
	 * @param bImmediate If true, switch immediately; if false, crossfade
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void SetIntensityLevel(EPMGIntensityLevel NewIntensity, bool bImmediate = false);

	/**
	 * Get current intensity level
	 */
	UFUNCTION(BlueprintPure, Category = "PMG|Adaptive")
	EPMGIntensityLevel GetCurrentIntensity() const { return CurrentIntensity; }

	/**
	 * Register music for an intensity level
	 * @param Level Intensity level
	 * @param Prompt Text prompt for music generation
	 * @param bGenerateNow If true, generate music immediately
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void RegisterIntensityMusic(EPMGIntensityLevel Level, const FString& Prompt, bool bGenerateNow = false);

	/**
	 * Start the adaptive music system
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void StartAdaptiveMusic();

	/**
	 * Stop the adaptive music system
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Adaptive")
	void StopAdaptiveMusic();

	/** Crossfade duration in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PMG|Adaptive")
	float CrossfadeDuration = 2.0f;

	/** Enable automatic intensity detection based on gameplay */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PMG|Adaptive")
	bool bEnableAutoIntensity = false;

	/** Master volume for adaptive music */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PMG|Adaptive", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MasterVolume = 1.0f;

protected:
	/** Current intensity level */
	UPROPERTY()
	EPMGIntensityLevel CurrentIntensity = EPMGIntensityLevel::Medium;

	/** Map of intensity levels to music prompts */
	UPROPERTY()
	TMap<EPMGIntensityLevel, FString> IntensityPrompts;

	/** Map of intensity levels to generated sound waves */
	UPROPERTY()
	TMap<EPMGIntensityLevel, class USoundWave*> IntensitySounds;

	/** Currently playing audio component */
	UPROPERTY()
	class UAudioComponent* CurrentAudioComponent = nullptr;

	/** Adaptive music system reference */
	UPROPERTY()
	class UAdaptiveMusic* AdaptiveMusicSystem = nullptr;

	/** Whether the system is currently active */
	UPROPERTY()
	bool bIsActive = false;

	/**
	 * Generate music for a specific intensity level
	 */
	void GenerateMusicForIntensity(EPMGIntensityLevel Level, const FString& Prompt);

	/**
	 * Perform transition to new intensity
	 */
	void TransitionToIntensity(EPMGIntensityLevel NewIntensity, bool bImmediate);

	/**
	 * Automatically detect intensity based on gameplay factors
	 */
	EPMGIntensityLevel DetectIntensityLevel();
};
