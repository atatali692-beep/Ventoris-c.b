using UnityEngine;

namespace Vantor.UnityPOC
{
    /// <summary>
    /// Zero-prefab scene bootstrapper. Runs automatically after scene load on Android
    /// to assemble lighting, terrain, bridges, animated ocean, bases, units, camera, and HUD.
    /// </summary>
    public static class VantorBootstrap
    {
        [RuntimeInitializeOnLoadMethod(RuntimeInitializeLoadType.AfterSceneLoad)]
        private static void Boot()
        {
            if (Object.FindFirstObjectByType<VantorTerrainBuilder>() != null) return;

            Screen.orientation = ScreenOrientation.LandscapeLeft;
            Screen.sleepTimeout = SleepTimeout.NeverSleep;
            Application.targetFrameRate = 60;

            // Lighting & atmosphere
            RenderSettings.ambientMode = UnityEngine.Rendering.AmbientMode.Trilight;
            RenderSettings.ambientSkyColor = new Color(0.55f, 0.70f, 0.88f);
            RenderSettings.ambientEquatorColor = new Color(0.45f, 0.48f, 0.50f);
            RenderSettings.ambientGroundColor = new Color(0.20f, 0.22f, 0.18f);
            RenderSettings.fog = true;
            RenderSettings.fogColor = new Color(0.58f, 0.70f, 0.80f);
            RenderSettings.fogMode = FogMode.Linear;
            RenderSettings.fogStartDistance = 75f;
            RenderSettings.fogEndDistance = 165f;

            var sunGo = new GameObject("SunLight");
            var sun = sunGo.AddComponent<Light>();
            sun.type = LightType.Directional;
            sun.color = new Color(1.0f, 0.94f, 0.82f);
            sun.intensity = 1.25f;
            sun.shadows = LightShadows.Soft;
            sunGo.transform.rotation = Quaternion.Euler(46f, -34f, 0f);

            // Camera
            Camera cam = Camera.main;
            if (cam == null)
            {
                var camGo = new GameObject("Main Camera");
                camGo.tag = "MainCamera";
                cam = camGo.AddComponent<Camera>();
                camGo.AddComponent<AudioListener>();
            }
            cam.clearFlags = CameraClearFlags.SolidColor;
            cam.backgroundColor = new Color(0.45f, 0.62f, 0.76f);
            cam.nearClipPlane = 0.5f;
            cam.farClipPlane = 240f;
            cam.fieldOfView = 44f;
            var rtsCam = cam.gameObject.AddComponent<VantorRTSCamera>();

            // Terrain & water
            var worldGo = new GameObject("VantorWorld");
            var terrain = worldGo.AddComponent<VantorTerrainBuilder>();
            terrain.BuildBattlefield();

            // Units & bases
            var unitsRoot = new GameObject("UnitsAndBases").transform;
            var factory = new VantorUnitFactory(terrain);

            // Vanguard (West - Blue)
            factory.SpawnCommandYard(new Vector3(-34f, 0f, 0f), VantorFaction.Vanguard, unitsRoot);
            factory.SpawnShipyard(new Vector3(-9.5f, 0f, 0f), VantorFaction.Vanguard, unitsRoot);
            factory.SpawnTank(new Vector3(-24f, 0f, 6f), VantorFaction.Vanguard, unitsRoot);
            factory.SpawnTank(new Vector3(-24f, 0f, -2f), VantorFaction.Vanguard, unitsRoot);
            factory.SpawnTank(new Vector3(-19f, 0f, 15f), VantorFaction.Vanguard, unitsRoot);
            factory.SpawnGunboat(new Vector3(-3.5f, 0f, 4f), VantorFaction.Vanguard, unitsRoot);
            factory.SpawnGunship(new Vector3(-15f, 0f, 12f), VantorFaction.Vanguard, unitsRoot);

            // Dominion (East - Red)
            factory.SpawnCommandYard(new Vector3(34f, 0f, 0f), VantorFaction.Dominion, unitsRoot);
            factory.SpawnShipyard(new Vector3(9.5f, 0f, 0f), VantorFaction.Dominion, unitsRoot);
            factory.SpawnTank(new Vector3(23f, 0f, 5f), VantorFaction.Dominion, unitsRoot);
            factory.SpawnTank(new Vector3(23f, 0f, -5f), VantorFaction.Dominion, unitsRoot);
            factory.SpawnGunboat(new Vector3(3.5f, 0f, -6f), VantorFaction.Dominion, unitsRoot);

            // Controller & HUD
            var ctrlGo = new GameObject("VantorRTSController");
            var ctrl = ctrlGo.AddComponent<VantorRTSController>();
            ctrl.Initialize(rtsCam, terrain, factory, unitsRoot);
        }
    }
}
