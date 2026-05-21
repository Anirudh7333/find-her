using UnrealBuildTool;

public class FindHer : ModuleRules
{
    public FindHer(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateIncludePaths.Add(ModuleDirectory);

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "AIModule",
            "NavigationSystem",
            "GameplayAbilities",
            "GameplayTags",
            "GameplayTasks",
            "Niagara",
            "UMG",
            "SlateCore",
            "Slate",
            "AnimGraphRuntime",
            "MotionWarping",
            "LevelSequence",
            "MovieScene",
            "CommonUI",
            "ModularGameplay",
        });

        PrivateDependencyModuleNames.AddRange(new string[]
        {
            "AnimationCore",
            "PhysicsCore",
            "RHI",
        });
    }
}
