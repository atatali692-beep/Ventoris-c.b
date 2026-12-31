using UnityEngine;

namespace Vantor.UnityPOC
{
    public enum VantorDomain
    {
        Ground,
        Naval,
        Air
    }

    public enum VantorFaction
    {
        Vanguard,
        Dominion
    }

    /// <summary>
    /// Procedurally constructs the Straitline Bay coastal RTS battlefield,
    /// twin bridges, animated ocean surface, and domain passability queries.
    /// Zero binary asset dependency — runs cleanly on Android immediately on launch.
    /// </summary>
    public class VantorTerrainBuilder : MonoBehaviour
    {
        public const float MapWidth = 120f;
        public const float MapDepth = 90f;
        public const float WaterLevel = 0.0f;
        public const float BridgeDeckY = 1.6f;

        private const int GridX = 96;
        private const int GridZ = 72;

        private MeshFilter waterFilter;
        private Vector3[] baseWaterVerts;
        private Vector3[] animWaterVerts;
        private float waveTime;

        public Material CreateSolidMaterial(Color color, float metallic = 0.15f, float smoothness = 0.35f, bool emissive = false)
        {
            Shader sh = Shader.Find("Standard");
            if (sh == null) sh = Shader.Find("Legacy Shaders/Diffuse");
            var mat = new Material(sh);
            mat.color = color;
            if (mat.HasProperty("_Metallic")) mat.SetFloat("_Metallic", metallic);
            if (mat.HasProperty("_Glossiness")) mat.SetFloat("_Glossiness", smoothness);
            if (emissive && mat.HasProperty("_EmissionColor"))
            {
                mat.EnableKeyword("_EMISSION");
                mat.SetColor("_EmissionColor", color * 1.4f);
            }
            return mat;
        }

        public static bool IsOnBridge(float x, float z)
        {
            bool inStraitX = Mathf.Abs(x) <= 13.5f;
            bool northBridge = Mathf.Abs(z - 16f) <= 3.6f;
            bool southBridge = Mathf.Abs(z + 16f) <= 3.6f;
            return inStraitX && (northBridge || southBridge);
        }

        public static float SampleTerrainHeight(float x, float z)
        {
            float halfW = MapWidth * 0.5f;
            float halfD = MapDepth * 0.5f;

            // Winding central naval strait running North-South
            float straitCenter = Mathf.Sin(z * 0.055f) * 3.2f;
            float straitHalfWidth = 11.2f + Mathf.Cos(z * 0.08f) * 1.8f;
            float distFromStrait = Mathf.Abs(x - straitCenter);

            // Base channel depth -> smooth coastal slope -> elevated mainlands
            float bankT = Mathf.InverseLerp(straitHalfWidth - 3.5f, straitHalfWidth + 6.5f, distFromStrait);
            float h = Mathf.Lerp(-3.2f, 1.35f, Mathf.SmoothStep(0f, 1f, bankT));

            // Natural undulating terrain outside strait
            if (bankT > 0.25f)
            {
                float und = Mathf.Sin(x * 0.14f) * Mathf.Cos(z * 0.12f) * 0.55f
                          + Mathf.PerlinNoise(x * 0.09f + 12f, z * 0.09f + 3f) * 0.85f;
                h += und * Mathf.Clamp01(bankT);
            }

            // Scenic cliff ridges near top and bottom edges
            float edgeZ = Mathf.Max(0f, Mathf.Abs(z) - (halfD - 10f)) / 10f;
            float edgeX = Mathf.Max(0f, Mathf.Abs(x) - (halfW - 8f)) / 8f;
            h += (edgeZ * edgeZ * 3.8f + edgeX * edgeX * 2.2f) * Mathf.Clamp01(bankT);

            // Flatten base plateaus for Vanguard (West) and Dominion (East)
            float westBase = Vector2.Distance(new Vector2(x, z), new Vector2(-34f, 0f));
            if (westBase < 16f)
            {
                h = Mathf.Lerp(1.65f, h, Mathf.SmoothStep(0f, 1f, Mathf.InverseLerp(9f, 16f, westBase)));
            }
            float eastBase = Vector2.Distance(new Vector2(x, z), new Vector2(34f, 0f));
            if (eastBase < 16f)
            {
                h = Mathf.Lerp(1.65f, h, Mathf.SmoothStep(0f, 1f, Mathf.InverseLerp(9f, 16f, eastBase)));
            }

            return h;
        }

        public static float SampleGroundOrBridgeY(float x, float z)
        {
            if (IsOnBridge(x, z)) return BridgeDeckY;
            return Mathf.Max(SampleTerrainHeight(x, z), WaterLevel);
        }

        public static bool CanTraverse(VantorDomain domain, float x, float z)
        {
            if (Mathf.Abs(x) > MapWidth * 0.48f || Mathf.Abs(z) > MapDepth * 0.46f) return false;
            if (domain == VantorDomain.Air) return true;

            bool onBridge = IsOnBridge(x, z);
            float h = SampleTerrainHeight(x, z);

            if (domain == VantorDomain.Ground)
            {
                if (onBridge) return true;
                return h >= 0.35f && h < 4.5f;
            }
            // Naval: stay in navigable water channel
            return !onBridge && h < -0.65f;
        }

        public void BuildBattlefield()
        {
            BuildTerrainMesh();
            BuildWaterMesh();
            BuildTwinBridges();
            BuildOreField(new Vector3(-24f, 0f, -24f), 9);
            BuildOreField(new Vector3(24f, 0f, 24f), 9);
            BuildOreField(new Vector3(-22f, 0f, 24f), 6);
            BuildOreField(new Vector3(22f, 0f, -24f), 6);
            BuildCoastalProps();
        }

        private void BuildTerrainMesh()
        {
            var go = new GameObject("StraitlineTerrain");
            go.transform.SetParent(transform, false);
            var mf = go.AddComponent<MeshFilter>();
            var mr = go.AddComponent<MeshRenderer>();
            var mc = go.AddComponent<MeshCollider>();

            var verts = new Vector3[(GridX + 1) * (GridZ + 1)];
            var colors = new Color[verts.Length];
            var tris = new int[GridX * GridZ * 6];

            int idx = 0;
            for (int z = 0; z <= GridZ; z++)
            {
                float tz = (float)z / GridZ;
                float wz = Mathf.Lerp(-MapDepth * 0.5f, MapDepth * 0.5f, tz);
                for (int x = 0; x <= GridX; x++)
                {
                    float tx = (float)x / GridX;
                    float wx = Mathf.Lerp(-MapWidth * 0.5f, MapWidth * 0.5f, tx);
                    float h = SampleTerrainHeight(wx, wz);
                    verts[idx] = new Vector3(wx, h, wz);

                    // Crisp military satellite palette via vertex colors
                    if (h < -1.8f) colors[idx] = new Color(0.06f, 0.17f, 0.26f);
                    else if (h < -0.25f) colors[idx] = new Color(0.11f, 0.36f, 0.44f);
                    else if (h < 0.6f) colors[idx] = new Color(0.76f, 0.67f, 0.48f);
                    else if (h < 2.2f) colors[idx] = new Color(0.28f, 0.37f, 0.22f);
                    else if (h < 3.4f) colors[idx] = new Color(0.36f, 0.41f, 0.27f);
                    else colors[idx] = new Color(0.33f, 0.32f, 0.30f);

                    idx++;
                }
            }

            int ti = 0;
            for (int z = 0; z < GridZ; z++)
            {
                for (int x = 0; x < GridX; x++)
                {
                    int a = z * (GridX + 1) + x;
                    int b = a + 1;
                    int c = a + (GridX + 1);
                    int d = c + 1;
                    tris[ti++] = a; tris[ti++] = c; tris[ti++] = b;
                    tris[ti++] = b; tris[ti++] = c; tris[ti++] = d;
                }
            }

            var mesh = new Mesh { name = "StraitlineTerrainMesh" };
            mesh.indexFormat = UnityEngine.Rendering.IndexFormat.UInt32;
            mesh.vertices = verts;
            mesh.colors = colors;
            mesh.triangles = tris;
            mesh.RecalculateNormals();

            mf.mesh = mesh;
            mc.sharedMesh = mesh;

            Shader vcol = Shader.Find("Sprites/Default");
            Shader std = Shader.Find("Particles/Standard Surface");
            if (std != null)
            {
                var mat = new Material(std);
                if (mat.HasProperty("_Glossiness")) mat.SetFloat("_Glossiness", 0.12f);
                if (mat.HasProperty("_Metallic")) mat.SetFloat("_Metallic", 0.05f);
                mr.material = mat;
            }
            else if (vcol != null)
            {
                mr.material = new Material(vcol);
            }
            else
            {
                mr.material = CreateSolidMaterial(new Color(0.32f, 0.40f, 0.26f), 0.05f, 0.12f);
            }
            go.layer = 0;
        }

        private void BuildWaterMesh()
        {
            var go = new GameObject("AnimatedOcean");
            go.transform.SetParent(transform, false);
            waterFilter = go.AddComponent<MeshFilter>();
            var mr = go.AddComponent<MeshRenderer>();

            const int wx = 28;
            const int wz = 36;
            baseWaterVerts = new Vector3[(wx + 1) * (wz + 1)];
            animWaterVerts = new Vector3[baseWaterVerts.Length];
            var tris = new int[wx * wz * 6];

            int idx = 0;
            for (int z = 0; z <= wz; z++)
            {
                float pz = Mathf.Lerp(-MapDepth * 0.5f, MapDepth * 0.5f, (float)z / wz);
                for (int x = 0; x <= wx; x++)
                {
                    float px = Mathf.Lerp(-24f, 24f, (float)x / wx);
                    baseWaterVerts[idx] = new Vector3(px, WaterLevel, pz);
                    animWaterVerts[idx] = baseWaterVerts[idx];
                    idx++;
                }
            }

            int ti = 0;
            for (int z = 0; z < wz; z++)
            {
                for (int x = 0; x < wx; x++)
                {
                    int a = z * (wx + 1) + x;
                    int b = a + 1;
                    int c = a + (wx + 1);
                    int d = c + 1;
                    tris[ti++] = a; tris[ti++] = c; tris[ti++] = b;
                    tris[ti++] = b; tris[ti++] = c; tris[ti++] = d;
                }
            }

            var mesh = new Mesh { name = "StraitlineWaterMesh" };
            mesh.vertices = animWaterVerts;
            mesh.triangles = tris;
            mesh.RecalculateNormals();
            waterFilter.mesh = mesh;

            var waterMat = CreateSolidMaterial(new Color(0.08f, 0.38f, 0.52f, 0.78f), 0.12f, 0.85f);
            if (waterMat.HasProperty("_Mode"))
            {
                waterMat.SetFloat("_Mode", 3f);
                waterMat.SetInt("_SrcBlend", (int)UnityEngine.Rendering.BlendMode.SrcAlpha);
                waterMat.SetInt("_DstBlend", (int)UnityEngine.Rendering.BlendMode.OneMinusSrcAlpha);
                waterMat.SetInt("_ZWrite", 0);
                waterMat.DisableKeyword("_ALPHATEST_ON");
                waterMat.EnableKeyword("_ALPHABLEND_ON");
                waterMat.renderQueue = 3000;
            }
            mr.material = waterMat;
        }

        private void Update()
        {
            if (waterFilter == null || baseWaterVerts == null) return;
            waveTime += Time.deltaTime;
            for (int i = 0; i < baseWaterVerts.Length; i++)
            {
                Vector3 v = baseWaterVerts[i];
                float w1 = Mathf.Sin(v.x * 0.35f + waveTime * 1.9f) * 0.14f;
                float w2 = Mathf.Cos(v.z * 0.28f - waveTime * 1.4f) * 0.11f;
                animWaterVerts[i] = new Vector3(v.x, WaterLevel + w1 + w2, v.z);
            }
            waterFilter.mesh.vertices = animWaterVerts;
            waterFilter.mesh.RecalculateNormals();
        }

        private void BuildTwinBridges()
        {
            var steelMat = CreateSolidMaterial(new Color(0.28f, 0.30f, 0.32f), 0.65f, 0.45f);
            var stripeMat = CreateSolidMaterial(new Color(0.85f, 0.72f, 0.22f), 0.1f, 0.3f);
            var pillarMat = CreateSolidMaterial(new Color(0.36f, 0.37f, 0.38f), 0.2f, 0.25f);

            foreach (float bz in new[] { 16f, -16f })
            {
                var bridge = new GameObject(bz > 0 ? "NorthBridge" : "SouthBridge");
                bridge.transform.SetParent(transform, false);

                var deck = GameObject.CreatePrimitive(PrimitiveType.Cube);
                deck.transform.SetParent(bridge.transform, false);
                deck.transform.position = new Vector3(0f, BridgeDeckY - 0.25f, bz);
                deck.transform.localScale = new Vector3(31f, 0.5f, 6.4f);
                deck.GetComponent<Renderer>().material = steelMat;

                foreach (float side in new[] { -3.1f, 3.1f })
                {
                    var rail = GameObject.CreatePrimitive(PrimitiveType.Cube);
                    rail.transform.SetParent(bridge.transform, false);
                    rail.transform.position = new Vector3(0f, BridgeDeckY + 0.35f, bz + side);
                    rail.transform.localScale = new Vector3(31f, 0.7f, 0.4f);
                    rail.GetComponent<Renderer>().material = pillarMat;
                }

                for (float dx = -12f; dx <= 12f; dx += 4f)
                {
                    var dash = GameObject.CreatePrimitive(PrimitiveType.Cube);
                    dash.transform.SetParent(bridge.transform, false);
                    dash.transform.position = new Vector3(dx, BridgeDeckY + 0.02f, bz);
                    dash.transform.localScale = new Vector3(1.8f, 0.04f, 0.35f);
                    dash.GetComponent<Renderer>().material = stripeMat;
                    Destroy(dash.GetComponent<Collider>());
                }

                foreach (float px in new[] { -8f, 0f, 8f })
                {
                    var pier = GameObject.CreatePrimitive(PrimitiveType.Cylinder);
                    pier.transform.SetParent(bridge.transform, false);
                    pier.transform.position = new Vector3(px, -0.8f, bz);
                    pier.transform.localScale = new Vector3(1.6f, 2.2f, 4.6f);
                    pier.GetComponent<Renderer>().material = pillarMat;
                }
            }
        }

        private void BuildOreField(Vector3 center, int count)
        {
            var oreMat = CreateSolidMaterial(new Color(0.95f, 0.68f, 0.14f), 0.7f, 0.75f, true);
            var group = new GameObject("OreField");
            group.transform.SetParent(transform, false);

            for (int i = 0; i < count; i++)
            {
                float angle = i * Mathf.PI * 2f / count;
                float radius = (i % 2 == 0) ? 2.4f : 4.2f;
                float x = center.x + Mathf.Cos(angle) * radius;
                float z = center.z + Mathf.Sin(angle) * radius;
                float y = SampleTerrainHeight(x, z);
                if (y < 0.4f) continue;

                var crystal = GameObject.CreatePrimitive(PrimitiveType.Cube);
                crystal.transform.SetParent(group.transform, false);
                crystal.transform.position = new Vector3(x, y + 0.5f, z);
                crystal.transform.rotation = Quaternion.Euler(14f, angle * Mathf.Rad2Deg, 18f);
                crystal.transform.localScale = new Vector3(0.9f, 1.35f, 0.9f);
                crystal.GetComponent<Renderer>().material = oreMat;
                Destroy(crystal.GetComponent<Collider>());
            }
        }

        private void BuildCoastalProps()
        {
            var trunkMat = CreateSolidMaterial(new Color(0.28f, 0.21f, 0.14f), 0.0f, 0.1f);
            var leafMat = CreateSolidMaterial(new Color(0.18f, 0.30f, 0.15f), 0.0f, 0.2f);
            var treeCoords = new[]
            {
                new Vector2(-42f, 22f), new Vector2(-45f, 19f), new Vector2(-39f, 26f),
                new Vector2(-44f, -21f), new Vector2(-38f, -24f), new Vector2(-47f, -15f),
                new Vector2(42f, 22f), new Vector2(45f, 18f), new Vector2(39f, 25f),
                new Vector2(44f, -22f), new Vector2(38f, -25f), new Vector2(46f, -14f),
            };

            var root = new GameObject("Trees");
            root.transform.SetParent(transform, false);
            foreach (var c in treeCoords)
            {
                float y = SampleTerrainHeight(c.x, c.y);
                if (y < 0.7f) continue;

                var trunk = GameObject.CreatePrimitive(PrimitiveType.Cylinder);
                trunk.transform.SetParent(root.transform, false);
                trunk.transform.position = new Vector3(c.x, y + 0.9f, c.y);
                trunk.transform.localScale = new Vector3(0.45f, 0.9f, 0.45f);
                trunk.GetComponent<Renderer>().material = trunkMat;
                Destroy(trunk.GetComponent<Collider>());

                var canopy = GameObject.CreatePrimitive(PrimitiveType.Sphere);
                canopy.transform.SetParent(root.transform, false);
                canopy.transform.position = new Vector3(c.x, y + 2.2f, c.y);
                canopy.transform.localScale = new Vector3(2.2f, 1.8f, 2.2f);
                canopy.GetComponent<Renderer>().material = leafMat;
                Destroy(canopy.GetComponent<Collider>());
            }
        }
    }
}
