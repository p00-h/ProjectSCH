// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ProjectSCH : ModuleRules
{
	public ProjectSCH(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
				"Core"
			, 	"CoreUObject"
			, 	"Engine"
			, 	"InputCore"
			, 	"EnhancedInput"
			,	"AIModule"
			,	"NavigationSystem"
			,	"GameplayTasks"
			,	"Niagara"
			,   "UMG"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
		
		PublicIncludePaths.AddRange(new string[] { "ProjectSCH" });
		PublicIncludePaths.AddRange(new string[]
		{
			"ProjectSCH/Public",
			"ProjectSCH/Public/Item",
			"ProjectSCH/Public/Character"
		});
		PrivateIncludePaths.AddRange(new string[]
		{
			"ProjectSCH/Private",
			"ProjectSCH/Private/Item",
			"ProjectSCH/Private/Character"
		});
		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
