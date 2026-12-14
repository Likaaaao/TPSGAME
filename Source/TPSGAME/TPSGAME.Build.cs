// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TPSGAME : ModuleRules
{
	public TPSGAME(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"Niagara",
			"NetCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		// Add the module root to the include paths so subfolders can be included as
		// "Core/XXX.h". UBT does not add module subdirectories on its own.
		PublicIncludePaths.AddRange(new string[] {
			"TPSGAME"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
