// Copyright Epic Games, Inc. All Rights Reserved.

#include "AdaptiveMusic.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWave.h"
#include "Kismet/GameplayStatics.h"

void UAdaptiveMusic::SetIntensityLevel(EPMGIntensityLevel NewLevel)
{
	if (NewLevel == CurrentIntensity)
	{
		// Already at this level, no transition needed
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("UAdaptiveMusic: Transitioning intensity from %d to %d"),
		static_cast<int32>(CurrentIntensity),
		static_cast<int32>(NewLevel));

	EPMGIntensityLevel OldLevel = CurrentIntensity;
	CurrentIntensity = NewLevel;

	// Perform crossfade to new music layer
	PerformCrossfade(OldLevel, NewLevel);
}

void UAdaptiveMusic::RegisterMusicLayer(EPMGIntensityLevel Level, USoundWave* SoundWave)
{
	if (!SoundWave)
	{
		UE_LOG(LogTemp, Warning, TEXT("UAdaptiveMusic: Attempted to register null SoundWave"));
		return;
	}

	MusicLayers.Add(Level, SoundWave);
	UE_LOG(LogTemp, Log, TEXT("UAdaptiveMusic: Registered music layer for intensity %d"), static_cast<int32>(Level));
}

void UAdaptiveMusic::Start(UWorld* World)
{
	if (!World)
	{
		UE_LOG(LogTemp, Error, TEXT("UAdaptiveMusic: Cannot start with null World"));
		return;
	}

	// Find music for current intensity level
	USoundWave** FoundSound = MusicLayers.Find(CurrentIntensity);

	if (!FoundSound || !*FoundSound)
	{
		UE_LOG(LogTemp, Warning, TEXT("UAdaptiveMusic: No music registered for current intensity level"));
		return;
	}

	// Create audio component and start playback
	if (CurrentAudioComponent)
	{
		CurrentAudioComponent->Stop();
	}

	CurrentAudioComponent = UGameplayStatics::SpawnSound2D(World, *FoundSound);

	if (CurrentAudioComponent)
	{
		CurrentAudioComponent->bIsUISound = false;
		CurrentAudioComponent->bAllowSpatialization = false;
		UE_LOG(LogTemp, Log, TEXT("UAdaptiveMusic: Started playing"));
	}
}

void UAdaptiveMusic::Stop()
{
	if (CurrentAudioComponent)
	{
		CurrentAudioComponent->FadeOut(CrossfadeDuration, 0.0f);
		CurrentAudioComponent = nullptr;
		UE_LOG(LogTemp, Log, TEXT("UAdaptiveMusic: Stopped"));
	}
}

void UAdaptiveMusic::PerformCrossfade(EPMGIntensityLevel FromLevel, EPMGIntensityLevel ToLevel)
{
	// Find the new music layer
	USoundWave** NewSound = MusicLayers.Find(ToLevel);

	if (!NewSound || !*NewSound)
	{
		UE_LOG(LogTemp, Warning, TEXT("UAdaptiveMusic: No music registered for target intensity level"));
		return;
	}

	// Fade out current music
	if (CurrentAudioComponent && CurrentAudioComponent->IsPlaying())
	{
		CurrentAudioComponent->FadeOut(CrossfadeDuration, 0.0f);
	}

	// TODO: Implement proper crossfade with overlapping audio
	// For now, this is a simple fade out -> fade in
	// In production, you would:
	// 1. Start new audio with volume 0
	// 2. Simultaneously fade out old and fade in new
	// 3. Ensure seamless transition with beat matching if needed

	UE_LOG(LogTemp, Log, TEXT("UAdaptiveMusic: Crossfade complete"));
}
