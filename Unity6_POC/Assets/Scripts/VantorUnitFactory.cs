using UnityEngine;

namespace Vantor.UnityPOC
{
    /// <summary>
    /// Procedural 3D military structure and unit mesh builder.
    /// Produces layered, silhouette-readable RTS assets with zero external binary files.
    /// </summary>
    public class VantorUnitFactory
    {
        private readonly VantorTerrainBuilder terrain;
        private readonly Material vanguardMat;
        private readonly Material dominionMat;
        private readonly Material darkMetalMat;
        private readonly Material steelMat;
        private readonly Material ringMat;
        private readonly Material beaconBlueMat;
        private readonly Material beaconRedMat;

        public VantorUnitFactory(VantorTerrainBuilder terrainBuilder)
        {
            terrain = terrainBuilder;
            vanguardMat = terrain.CreateSolidMaterial(new Color(0.14f, 0.44f, 0.86f), 0.35f, 0.55f);
            dominionMat = terrain.CreateSolidMaterial(new Color(0.78f, 0.16f, 0.18f), 0.35f, 0.55f);
            darkMetalMat = terrain.CreateSolidMaterial(new Color(0.16f, 0.18f, 0.20f), 0.65f, 0.4f);
            steelMat = terrain.CreateSolidMaterial(new Color(0.55f, 0.58f, 0.62f), 0.7f, 0.5f);
            ringMat = terrain.CreateSolidMaterial(new Color(0.18f, 0.95f, 1.0f), 0.0f, 0.9f, true);
            beaconBlueMat = terrain.CreateSolidMaterial(new Color(0.25f, 0.75f, 1.0f), 0.0f, 0.9f, true);
            beaconRedMat = terrain.CreateSolidMaterial(new Color(1.0f, 0.25f, 0.2f), 0.0f, 0.9f, true);
        }

        private Material FactionMat(VantorFaction f) => f == VantorFaction.Vanguard ? vanguardMat : dominionMat;
        private Material BeaconMat(VantorFaction f) => f == VantorFaction.Vanguard ? beaconBlueMat : beaconRedMat;

        private GameObject AddPart(Transform parent, PrimitiveType type, Vector3 localPos, Vector3 scale, Material mat, bool keepCollider = false)
        {
            var p = GameObject.CreatePrimitive(type);
            p.transform.SetParent(parent, false);
            p.transform.localPosition = localPos;
            p.transform.localScale = scale;
            p.GetComponent<Renderer>().material = mat;
            if (!keepCollider) Object.Destroy(p.GetComponent<Collider>());
            return p;
        }

        private GameObject CreateSelectionRing(Transform parent, float diameter)
        {
            var ring = AddPart(parent, PrimitiveType.Cylinder, new Vector3(0f, 0.09f, 0f), new Vector3(diameter, 0.03f, diameter), ringMat);
            ring.name = "SelectionRing";
            ring.SetActive(false);
            return ring;
        }

        public GameObject SpawnCommandYard(Vector3 pos, VantorFaction faction, Transform parent)
        {
            float y = VantorTerrainBuilder.SampleTerrainHeight(pos.x, pos.z);
            var root = new GameObject($"{faction}_CommandYard");
            root.transform.SetParent(parent, false);
            root.transform.position = new Vector3(pos.x, y, pos.z);

            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.4f, 0f), new Vector3(7.6f, 0.8f, 6.4f), darkMetalMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(-0.6f, 1.55f, 0f), new Vector3(4.6f, 1.6f, 4.4f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(2.2f, 1.15f, -0.5f), new Vector3(2.2f, 0.8f, 3.2f), steelMat);
            AddPart(root.transform, PrimitiveType.Cylinder, new Vector3(-1.4f, 3.2f, 0.8f), new Vector3(0.4f, 1.0f, 0.4f), steelMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(-1.4f, 4.2f, 0.8f), new Vector3(2.0f, 0.7f, 0.25f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Sphere, new Vector3(2.4f, 1.9f, 1.6f), new Vector3(0.6f, 0.6f, 0.6f), BeaconMat(faction));
            return root;
        }

        public GameObject SpawnShipyard(Vector3 pos, VantorFaction faction, Transform parent)
        {
            var root = new GameObject($"{faction}_Shipyard");
            root.transform.SetParent(parent, false);
            root.transform.position = new Vector3(pos.x, VantorTerrainBuilder.WaterLevel, pos.z);

            // Twin piers over water
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(-1.8f, 0.35f, 0f), new Vector3(1.2f, 0.7f, 7.2f), steelMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(1.8f, 0.35f, 0f), new Vector3(1.2f, 0.7f, 7.2f), steelMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.4f, -3.2f), new Vector3(4.8f, 0.8f, 1.4f), darkMetalMat);
            // Gantry crane arch
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(-1.8f, 2.2f, -1.0f), new Vector3(0.45f, 3.2f, 0.45f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(1.8f, 2.2f, -1.0f), new Vector3(0.45f, 3.2f, 0.45f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 3.8f, -1.0f), new Vector3(4.4f, 0.45f, 0.6f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Sphere, new Vector3(0f, 4.3f, -1.0f), new Vector3(0.55f, 0.55f, 0.55f), BeaconMat(faction));
            return root;
        }

        public VantorUnit SpawnTank(Vector3 pos, VantorFaction faction, Transform parent)
        {
            float y = VantorTerrainBuilder.SampleGroundOrBridgeY(pos.x, pos.z);
            var root = new GameObject($"{faction}_Tank");
            root.transform.SetParent(parent, false);
            root.transform.position = new Vector3(pos.x, y, pos.z);
            root.transform.rotation = Quaternion.Euler(0f, faction == VantorFaction.Vanguard ? 90f : -90f, 0f);

            var col = root.AddComponent<BoxCollider>();
            col.center = new Vector3(0f, 0.8f, 0f);
            col.size = new Vector3(2.8f, 1.8f, 3.8f);

            AddPart(root.transform, PrimitiveType.Cube, new Vector3(-0.95f, 0.38f, 0f), new Vector3(0.55f, 0.7f, 3.4f), darkMetalMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0.95f, 0.38f, 0f), new Vector3(0.55f, 0.7f, 3.4f), darkMetalMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.62f, 0f), new Vector3(1.9f, 0.65f, 3.1f), FactionMat(faction));

            var turret = new GameObject("Turret").transform;
            turret.SetParent(root.transform, false);
            turret.localPosition = new Vector3(0f, 1.15f, -0.1f);
            AddPart(turret, PrimitiveType.Cube, Vector3.zero, new Vector3(1.35f, 0.65f, 1.65f), steelMat);
            var barrel = AddPart(turret, PrimitiveType.Cylinder, new Vector3(0f, 0.08f, 1.45f), new Vector3(0.22f, 1.1f, 0.22f), darkMetalMat);
            barrel.transform.localRotation = Quaternion.Euler(90f, 0f, 0f);

            var u = root.AddComponent<VantorUnit>();
            u.unitName = "MBT-7 Vanguard";
            u.domain = VantorDomain.Ground;
            u.faction = faction;
            u.moveSpeed = 8.0f;
            u.turretTransform = turret;
            u.selectionRing = CreateSelectionRing(root.transform, 4.2f);
            return u;
        }

        public VantorUnit SpawnGunboat(Vector3 pos, VantorFaction faction, Transform parent)
        {
            var root = new GameObject($"{faction}_Gunboat");
            root.transform.SetParent(parent, false);
            root.transform.position = new Vector3(pos.x, VantorTerrainBuilder.WaterLevel + 0.1f, pos.z);
            root.transform.rotation = Quaternion.Euler(0f, faction == VantorFaction.Vanguard ? 180f : 0f, 0f);

            var col = root.AddComponent<BoxCollider>();
            col.center = new Vector3(0f, 0.7f, 0f);
            col.size = new Vector3(2.4f, 1.6f, 5.2f);

            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.35f, 0f), new Vector3(1.9f, 0.75f, 4.6f), darkMetalMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.9f, -0.4f), new Vector3(1.3f, 0.75f, 2.0f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 1.65f, -0.6f), new Vector3(0.4f, 0.9f, 0.4f), steelMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.85f, 1.6f), new Vector3(0.75f, 0.45f, 0.9f), steelMat);

            var u = root.AddComponent<VantorUnit>();
            u.unitName = "Corvette MK-II";
            u.domain = VantorDomain.Naval;
            u.faction = faction;
            u.moveSpeed = 6.5f;
            u.selectionRing = CreateSelectionRing(root.transform, 5.4f);
            return u;
        }

        public VantorUnit SpawnGunship(Vector3 pos, VantorFaction faction, Transform parent)
        {
            var root = new GameObject($"{faction}_Gunship");
            root.transform.SetParent(parent, false);
            root.transform.position = new Vector3(pos.x, 7.2f, pos.z);
            root.transform.rotation = Quaternion.Euler(0f, 90f, 0f);

            var col = root.AddComponent<BoxCollider>();
            col.center = Vector3.zero;
            col.size = new Vector3(3.2f, 2.0f, 4.2f);

            AddPart(root.transform, PrimitiveType.Cube, Vector3.zero, new Vector3(1.1f, 0.9f, 3.0f), FactionMat(faction));
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, 0.1f, -2.2f), new Vector3(0.32f, 0.35f, 2.0f), steelMat);
            AddPart(root.transform, PrimitiveType.Cube, new Vector3(0f, -0.1f, 0.2f), new Vector3(2.8f, 0.18f, 0.8f), darkMetalMat);

            var rotor = new GameObject("MainRotor").transform;
            rotor.SetParent(root.transform, false);
            rotor.localPosition = new Vector3(0f, 0.72f, 0.15f);
            AddPart(rotor, PrimitiveType.Cube, Vector3.zero, new Vector3(4.6f, 0.08f, 0.26f), darkMetalMat);
            AddPart(rotor, PrimitiveType.Cube, Vector3.zero, new Vector3(0.26f, 0.08f, 4.6f), darkMetalMat);

            var u = root.AddComponent<VantorUnit>();
            u.unitName = "Kestrel Recon";
            u.domain = VantorDomain.Air;
            u.faction = faction;
            u.moveSpeed = 12.5f;
            u.cruiseAltitude = 7.2f;
            u.rotorTransform = rotor;
            u.selectionRing = CreateSelectionRing(root.transform, 4.4f);
            return u;
        }
    }
}
