// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UE5PMGRuntime : ModuleRules
{
	public UE5PMGRuntime(ReadOnlyTargetRules Target) : base(Target)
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
				"UE5PMGCore",
				// Add other public dependencies here
			}
		);


		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"AudioMixer",
				"AudioExtensions",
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
