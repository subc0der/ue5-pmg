// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "AudioProcessor.generated.h"

/**
 * Audio processing utilities
 * Handles post-processing of generated audio, effects, and format conversion
 */
UCLASS(BlueprintType)
class UE5PMGCORE_API UAudioProcessor : public UObject
{
	GENERATED_BODY()

public:
	/**
	 * Apply normalization to audio data
	 * @param AudioData Raw audio samples
	 * @param TargetLevel Target normalization level in dB
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Audio")
	static void NormalizeAudio(UPARAM(ref) TArray<float>& AudioData, float TargetLevel = -3.0f);

	/**
	 * Apply fade in/out to audio
	 * @param AudioData Raw audio samples
	 * @param FadeInDuration Fade in duration in seconds
	 * @param FadeOutDuration Fade out duration in seconds
	 * @param SampleRate Sample rate of the audio
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Audio")
	static void ApplyFade(UPARAM(ref) TArray<float>& AudioData, float FadeInDuration, float FadeOutDuration, int32 SampleRate);

	/**
	 * Mix multiple audio sources together
	 * @param AudioSources Array of audio data arrays to mix
	 * @param Weights Mixing weights for each source
	 * @return Mixed audio data
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Audio")
	static TArray<float> MixAudioSources(const TArray<TArray<float>>& AudioSources, const TArray<float>& Weights);

	/**
	 * Convert stereo to mono
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Audio")
	static TArray<float> StereoToMono(const TArray<float>& StereoData);

	/**
	 * Apply simple low-pass filter
	 */
	UFUNCTION(BlueprintCallable, Category = "PMG|Audio")
	static void ApplyLowPassFilter(UPARAM(ref) TArray<float>& AudioData, float CutoffFrequency, int32 SampleRate);

protected:
	/** Calculate RMS level of audio */
	static float CalculateRMS(const TArray<float>& AudioData);
};
