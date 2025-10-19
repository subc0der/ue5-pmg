// Copyright Epic Games, Inc. All Rights Reserved.

#include "AdaptiveMusicComponent.h"
#include "AdaptiveMusic.h"
#include "PMGBlueprintLibrary.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

UAdaptiveMusicComponent::UAdaptiveMusicComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.5f; // Update twice per second
}

void UAdaptiveMusicComponent::BeginPlay()
{
	Super::BeginPlay();

	// Create adaptive music system
	AdaptiveMusicSystem = NewObject<UAdaptiveMusic>(this);

	if (AdaptiveMusicSystem)
	{
		AdaptiveMusicSystem->SetCrossfadeDuration(CrossfadeDuration);
	}
}

void UAdaptiveMusicComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	StopAdaptiveMusic();
	Super::EndPlay(EndPlayReason);
}

void UAdaptiveMusicComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsActive && bEnableAutoIntensity)
	{
		// Automatically detect and adjust intensity
		EPMGIntensityLevel DetectedLevel = DetectIntensityLevel();

		if (DetectedLevel != CurrentIntensity)
		{
			SetIntensityLevel(DetectedLevel, false);
		}
	}
}

void UAdaptiveMusicComponent::SetIntensityLevel(EPMGIntensityLevel NewIntensity, bool bImmediate)
{
	if (!bIsActive)
	{
		UE_LOG(LogTemp, Warning, TEXT("AdaptiveMusicComponent: Cannot set intensity - system not active"));
		return;
	}

	if (NewIntensity == CurrentIntensity && !bImmediate)
	{
		return; // Already at this level
	}

	UE_LOG(LogTemp, Log, TEXT("AdaptiveMusicComponent: Setting intensity to %d"), static_cast<int32>(NewIntensity));

	TransitionToIntensity(NewIntensity, bImmediate);
}

void UAdaptiveMusicComponent::RegisterIntensityMusic(EPMGIntensityLevel Level, const FString& Prompt, bool bGenerateNow)
{
	IntensityPrompts.Add(Level, Prompt);

	if (bGenerateNow)
	{
		GenerateMusicForIntensity(Level, Prompt);
	}
}

void UAdaptiveMusicComponent::StartAdaptiveMusic()
{
	if (bIsActive)
	{
		UE_LOG(LogTemp, Warning, TEXT("AdaptiveMusicComponent: Already active"));
		return;
	}

	if (!AdaptiveMusicSystem)
	{
		UE_LOG(LogTemp, Error, TEXT("AdaptiveMusicComponent: Adaptive music system not initialized"));
		return;
	}

	// Generate music for all registered intensity levels if not already generated
	for (const auto& Pair : IntensityPrompts)
	{
		if (!IntensitySounds.Contains(Pair.Key))
		{
			GenerateMusicForIntensity(Pair.Key, Pair.Value);
		}
	}

	// Register sounds with adaptive music system
	for (const auto& Pair : IntensitySounds)
	{
		AdaptiveMusicSystem->RegisterMusicLayer(Pair.Key, Pair.Value);
	}

	// Start playing at current intensity
	AdaptiveMusicSystem->Start(GetWorld());
	bIsActive = true;

	UE_LOG(LogTemp, Log, TEXT("AdaptiveMusicComponent: Started adaptive music"));
}

void UAdaptiveMusicComponent::StopAdaptiveMusic()
{
	if (!bIsActive)
	{
		return;
	}

	if (AdaptiveMusicSystem)
	{
		AdaptiveMusicSystem->Stop();
	}

	if (CurrentAudioComponent)
	{
		CurrentAudioComponent->Stop();
		CurrentAudioComponent = nullptr;
	}

	bIsActive = false;

	UE_LOG(LogTemp, Log, TEXT("AdaptiveMusicComponent: Stopped adaptive music"));
}

void UAdaptiveMusicComponent::GenerateMusicForIntensity(EPMGIntensityLevel Level, const FString& Prompt)
{
	UE_LOG(LogTemp, Log, TEXT("AdaptiveMusicComponent: Generating music for intensity %d with prompt: %s"),
		static_cast<int32>(Level), *Prompt);

	// Generate music using Blueprint library
	USoundWave* GeneratedSound = UPMGBlueprintLibrary::GenerateMusicSimple(this, Prompt, 60.0f);

	if (GeneratedSound)
	{
		IntensitySounds.Add(Level, GeneratedSound);
		UE_LOG(LogTemp, Log, TEXT("AdaptiveMusicComponent: Successfully generated music for intensity %d"),
			static_cast<int32>(Level));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("AdaptiveMusicComponent: Failed to generate music for intensity %d"),
			static_cast<int32>(Level));
	}
}

void UAdaptiveMusicComponent::TransitionToIntensity(EPMGIntensityLevel NewIntensity, bool bImmediate)
{
	CurrentIntensity = NewIntensity;

	if (AdaptiveMusicSystem)
	{
		AdaptiveMusicSystem->SetIntensityLevel(NewIntensity);
	}
}

EPMGIntensityLevel UAdaptiveMusicComponent::DetectIntensityLevel()
{
	// TODO: Implement automatic intensity detection
	// This could be based on:
	// - Number of nearby enemies
	// - Player health
	// - Distance to objectives
	// - Combat state
	// - Custom game-specific metrics

	// For now, return current intensity
	return CurrentIntensity;
}
