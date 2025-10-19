// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UE5PMGCore : ModuleRules
{
	public UE5PMGCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(
			new string[] {
				// Add public include paths here
			}
		);


		PrivateIncludePaths.AddRange(
			new string[] {
				// Add private include paths here
			}
		);


		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"AudioExtensions",
				"SignalProcessing",
				// Add other public dependencies here
			}
		);


		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"Projects",
				"AudioMixer",
				// Add private dependencies here
			}
		);


		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// Add any modules that should be dynamically loaded here
			}
		);
	}
}
