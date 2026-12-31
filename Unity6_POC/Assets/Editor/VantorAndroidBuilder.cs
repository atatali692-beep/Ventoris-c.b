using System;
using System.IO;
using UnityEditor;
using UnityEditor.Build.Reporting;
using UnityEditor.SceneManagement;
using UnityEngine;

namespace Vantor.UnityPOC.Editor
{
    /// <summary>
    /// Headless CI Android APK builder invoked by GameCI (unity-builder@v4).
    /// Creates an empty bootstrap scene, applies Android Landscape/ARM64/IL2CPP settings,
    /// and compiles a standalone installable .apk with honest exit codes.
    /// </summary>
    public static class VantorAndroidBuilder
    {
        public static void BuildAndroidApk()
        {
            const string scenePath = "Assets/Scenes/VantorBootstrap.unity";
            Directory.CreateDirectory(Path.Combine(Application.dataPath, "Scenes"));

            var scene = EditorSceneManager.NewScene(NewSceneSetup.EmptyScene, NewSceneMode.Single);
            EditorSceneManager.SaveScene(scene, scenePath);
            EditorBuildSettings.scenes = new[] { new EditorBuildSettingsScene(scenePath, true) };

            PlayerSettings.companyName = "VANTORIS";
            PlayerSettings.productName = "VANTORIS POC";
            PlayerSettings.bundleVersion = "0.1.0";
            PlayerSettings.SetApplicationIdentifier(BuildTargetGroup.Android, "com.vantoris.unity6poc");

            // Mandatory Landscape lock
            PlayerSettings.defaultInterfaceOrientation = UIOrientation.LandscapeLeft;
            PlayerSettings.allowedAutorotateToPortrait = false;
            PlayerSettings.allowedAutorotateToPortraitUpsideDown = false;
            PlayerSettings.allowedAutorotateToLandscapeLeft = true;
            PlayerSettings.allowedAutorotateToLandscapeRight = true;

            // Android modern arm64 + IL2CPP settings
            PlayerSettings.Android.minSdkVersion = AndroidApiLevel.AndroidApiLevel26;
            PlayerSettings.Android.targetSdkVersion = (AndroidApiLevel)35;
            PlayerSettings.Android.bundleVersionCode = 1;
            PlayerSettings.SetScriptingBackend(BuildTargetGroup.Android, ScriptingImplementation.IL2CPP);
            PlayerSettings.Android.targetArchitectures = AndroidArchitecture.ARM64;
            EditorUserBuildSettings.buildAppBundle = false;

            string outPath = GetArg("-customBuildPath");
            if (string.IsNullOrEmpty(outPath))
                outPath = Environment.GetEnvironmentVariable("BUILD_OUTPUT_PATH");
            if (string.IsNullOrEmpty(outPath))
                outPath = Path.Combine(Directory.GetCurrentDirectory(), "build/Android/VANTORIS_Unity6_POC.apk");
            if (!outPath.EndsWith(".apk", StringComparison.OrdinalIgnoreCase))
                outPath = Path.Combine(outPath, "VANTORIS_Unity6_POC.apk");
            string outDir = Path.GetDirectoryName(outPath);
            if (!string.IsNullOrEmpty(outDir)) Directory.CreateDirectory(outDir);

            var options = new BuildPlayerOptions
            {
                scenes = new[] { scenePath },
                locationPathName = outPath,
                target = BuildTarget.Android,
                options = BuildOptions.None
            };

            BuildReport report = BuildPipeline.BuildPlayer(options);
            BuildSummary summary = report.summary;
            Debug.Log($"[VantorAndroidBuilder] Result={summary.result}, Size={summary.totalSize} bytes, Output={summary.outputPath}");

            if (summary.result != BuildResult.Succeeded)
            {
                Debug.LogError($"[VantorAndroidBuilder] Build FAILED with {summary.totalErrors} error(s).");
                if (Application.isBatchMode) EditorApplication.Exit(1);
                throw new Exception($"Unity 6 Android build failed: {summary.result}");
            }
        }

        private static string GetArg(string name)
        {
            string[] args = Environment.GetCommandLineArgs();
            for (int i = 0; i < args.Length - 1; i++)
            {
                if (string.Equals(args[i], name, StringComparison.OrdinalIgnoreCase))
                    return args[i + 1];
            }
            return null;
        }
    }
}
