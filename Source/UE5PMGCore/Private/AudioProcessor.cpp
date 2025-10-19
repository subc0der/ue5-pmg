// Copyright Epic Games, Inc. All Rights Reserved.

#include "AudioProcessor.h"
#include "DSP/Dsp.h"

void UAudioProcessor::NormalizeAudio(TArray<float>& AudioData, float TargetLevel)
{
	if (AudioData.Num() == 0)
	{
		return;
	}

	// Calculate current RMS level
	float CurrentRMS = CalculateRMS(AudioData);

	if (CurrentRMS <= 0.0f)
	{
		return;
	}

	// Convert target level from dB to linear
	float TargetLinear = FMath::Pow(10.0f, TargetLevel / 20.0f);

	// Calculate gain needed
	float Gain = TargetLinear / CurrentRMS;

	// Apply gain to all samples
	for (float& Sample : AudioData)
	{
		Sample *= Gain;
		// Clamp to prevent clipping
		Sample = FMath::Clamp(Sample, -1.0f, 1.0f);
	}

	UE_LOG(LogTemp, Log, TEXT("UAudioProcessor: Normalized audio with gain %.2f"), Gain);
}

void UAudioProcessor::ApplyFade(TArray<float>& AudioData, float FadeInDuration, float FadeOutDuration, int32 SampleRate)
{
	if (AudioData.Num() == 0 || SampleRate <= 0)
	{
		return;
	}

	int32 FadeInSamples = static_cast<int32>(FadeInDuration * SampleRate);
	int32 FadeOutSamples = static_cast<int32>(FadeOutDuration * SampleRate);

	// Apply fade in
	for (int32 i = 0; i < FMath::Min(FadeInSamples, AudioData.Num()); ++i)
	{
		float FadeFactor = static_cast<float>(i) / FadeInSamples;
		AudioData[i] *= FadeFactor;
	}

	// Apply fade out
	int32 FadeOutStart = FMath::Max(0, AudioData.Num() - FadeOutSamples);
	for (int32 i = FadeOutStart; i < AudioData.Num(); ++i)
	{
		float FadeFactor = static_cast<float>(AudioData.Num() - i) / FadeOutSamples;
		AudioData[i] *= FadeFactor;
	}

	UE_LOG(LogTemp, Log, TEXT("UAudioProcessor: Applied fade in/out"));
}

TArray<float> UAudioProcessor::MixAudioSources(const TArray<TArray<float>>& AudioSources, const TArray<float>& Weights)
{
	TArray<float> MixedAudio;

	if (AudioSources.Num() == 0 || AudioSources.Num() != Weights.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("UAudioProcessor: Invalid input for audio mixing"));
		return MixedAudio;
	}

	// Find the longest audio source
	int32 MaxLength = 0;
	for (const TArray<float>& Source : AudioSources)
	{
		MaxLength = FMath::Max(MaxLength, Source.Num());
	}

	MixedAudio.SetNumZeroed(MaxLength);

	// Mix all sources with their weights
	for (int32 SourceIndex = 0; SourceIndex < AudioSources.Num(); ++SourceIndex)
	{
		const TArray<float>& Source = AudioSources[SourceIndex];
		float Weight = Weights[SourceIndex];

		for (int32 SampleIndex = 0; SampleIndex < Source.Num(); ++SampleIndex)
		{
			MixedAudio[SampleIndex] += Source[SampleIndex] * Weight;
		}
	}

	// Normalize to prevent clipping
	NormalizeAudio(MixedAudio, -3.0f);

	return MixedAudio;
}

TArray<float> UAudioProcessor::StereoToMono(const TArray<float>& StereoData)
{
	TArray<float> MonoData;

	if (StereoData.Num() % 2 != 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("UAudioProcessor: Stereo data has odd number of samples"));
		return MonoData;
	}

	MonoData.Reserve(StereoData.Num() / 2);

	// Average left and right channels
	for (int32 i = 0; i < StereoData.Num(); i += 2)
	{
		float MonoSample = (StereoData[i] + StereoData[i + 1]) * 0.5f;
		MonoData.Add(MonoSample);
	}

	return MonoData;
}

void UAudioProcessor::ApplyLowPassFilter(TArray<float>& AudioData, float CutoffFrequency, int32 SampleRate)
{
	// Simple one-pole low-pass filter
	// This is a basic implementation; for production use a proper DSP filter

	if (AudioData.Num() == 0 || SampleRate <= 0)
	{
		return;
	}

	float RC = 1.0f / (2.0f * PI * CutoffFrequency);
	float dt = 1.0f / SampleRate;
	float Alpha = dt / (RC + dt);

	float PreviousOutput = 0.0f;

	for (int32 i = 0; i < AudioData.Num(); ++i)
	{
		float FilteredSample = PreviousOutput + Alpha * (AudioData[i] - PreviousOutput);
		AudioData[i] = FilteredSample;
		PreviousOutput = FilteredSample;
	}

	UE_LOG(LogTemp, Log, TEXT("UAudioProcessor: Applied low-pass filter at %.0f Hz"), CutoffFrequency);
}

float UAudioProcessor::CalculateRMS(const TArray<float>& AudioData)
{
	if (AudioData.Num() == 0)
	{
		return 0.0f;
	}

	double SumOfSquares = 0.0;

	for (float Sample : AudioData)
	{
		SumOfSquares += Sample * Sample;
	}

	return FMath::Sqrt(static_cast<float>(SumOfSquares / AudioData.Num()));
}
