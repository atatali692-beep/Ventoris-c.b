using System.Collections.Generic;
using UnityEngine;
using UnityEngine.EventSystems;
using UnityEngine.UI;

namespace Vantor.UnityPOC
{
    /// <summary>
    /// Handles tap selection, domain-safe move orders, credit production,
    /// and the mobile-first landscape Red Alert 2 inspired command sidebar UI.
    /// </summary>
    public class VantorRTSController : MonoBehaviour
    {
        public VantorRTSCamera rtsCamera;
        public VantorTerrainBuilder terrain;
        public VantorUnitFactory factory;
        public Transform unitsRoot;

        private readonly List<VantorUnit> allUnits = new List<VantorUnit>();
        private readonly List<VantorUnit> selectedUnits = new List<VantorUnit>();

        private int credits = 12500;
        private int tankCount = 0;
        private int boatCount = 0;
        private float fpsSmooth = 60f;

        private Text statusText;
        private Text creditsText;
        private Text fpsText;
        private Text toastText;
        private float toastTimer;

        private GameObject moveMarker;
        private float moveMarkerTimer;

        public void Initialize(VantorRTSCamera cam, VantorTerrainBuilder t, VantorUnitFactory f, Transform uRoot)
        {
            rtsCamera = cam;
            terrain = t;
            factory = f;
            unitsRoot = uRoot;

            // Collect initial units
            allUnits.AddRange(unitsRoot.GetComponentsInChildren<VantorUnit>());
            CreateMoveMarker();
            BuildHUD();
            SelectUnit(allUnits.Find(u => u.faction == VantorFaction.Vanguard), true);
        }

        private void CreateMoveMarker()
        {
            moveMarker = GameObject.CreatePrimitive(PrimitiveType.Cylinder);
            moveMarker.name = "MoveOrderMarker";
            moveMarker.transform.localScale = new Vector3(2.2f, 0.08f, 2.2f);
            moveMarker.GetComponent<Renderer>().material = terrain.CreateSolidMaterial(new Color(0.25f, 1.0f, 0.45f), 0f, 0.9f, true);
            Destroy(moveMarker.GetComponent<Collider>());
            moveMarker.SetActive(false);
        }

        private void Update()
        {
            fpsSmooth = Mathf.Lerp(fpsSmooth, 1f / Mathf.Max(Time.unscaledDeltaTime, 0.001f), 0.1f);
            if (fpsText != null) fpsText.text = $"{Mathf.RoundToInt(fpsSmooth)} FPS";
            if (creditsText != null) creditsText.text = $"$ {credits:N0}";

            if (toastTimer > 0f)
            {
                toastTimer -= Time.deltaTime;
                if (toastTimer <= 0f && toastText != null) toastText.text = "";
            }

            if (moveMarkerTimer > 0f)
            {
                moveMarkerTimer -= Time.deltaTime;
                float s = Mathf.Lerp(0.6f, 2.6f, moveMarkerTimer / 0.55f);
                moveMarker.transform.localScale = new Vector3(s, 0.08f, s);
                if (moveMarkerTimer <= 0f) moveMarker.SetActive(false);
            }

            if (rtsCamera != null && rtsCamera.ConsumeTap(out Vector2 screenPos))
            {
                HandleTap(screenPos);
            }
        }

        private void HandleTap(Vector2 screenPos)
        {
            Ray ray = Camera.main.ScreenPointToRay(screenPos);
            if (Physics.Raycast(ray, out RaycastHit hit, 250f))
            {
                var tappedUnit = hit.collider.GetComponentInParent<VantorUnit>();
                if (tappedUnit != null && tappedUnit.faction == VantorFaction.Vanguard)
                {
                    SelectUnit(tappedUnit, true);
                    ShowToast($"Selected: {tappedUnit.unitName}");
                    return;
                }

                if (selectedUnits.Count > 0)
                {
                    IssueMoveOrder(hit.point);
                    return;
                }
            }
            else if (selectedUnits.Count > 0)
            {
                // Plane fallback at water level for open-water taps
                var plane = new Plane(Vector3.up, new Vector3(0f, VantorTerrainBuilder.WaterLevel, 0f));
                if (plane.Raycast(ray, out float enter))
                {
                    IssueMoveOrder(ray.GetPoint(enter));
                }
            }
        }

        private void IssueMoveOrder(Vector3 target)
        {
            int accepted = 0;
            for (int i = 0; i < selectedUnits.Count; i++)
            {
                Vector3 offset = Vector3.zero;
                if (selectedUnits.Count > 1)
                {
                    float a = i * (Mathf.PI * 2f / selectedUnits.Count);
                    offset = new Vector3(Mathf.Cos(a) * 3.8f, 0f, Mathf.Sin(a) * 3.8f);
                }
                if (selectedUnits[i].TryOrderMove(target + offset))
                    accepted++;
            }

            if (accepted > 0)
            {
                moveMarker.transform.position = new Vector3(target.x, VantorTerrainBuilder.SampleGroundOrBridgeY(target.x, target.z) + 0.15f, target.z);
                moveMarker.SetActive(true);
                moveMarkerTimer = 0.55f;
                ShowToast($"Move order -> {accepted} unit(s)");
            }
            else
            {
                ShowToast("Blocked terrain for selected domain");
            }
        }

        private void SelectUnit(VantorUnit unit, bool clearOthers)
        {
            if (clearOthers)
            {
                foreach (var u in selectedUnits) u.SetSelected(false);
                selectedUnits.Clear();
            }
            if (unit != null && !selectedUnits.Contains(unit))
            {
                unit.SetSelected(true);
                selectedUnits.Add(unit);
            }
            UpdateStatus();
        }

        private void SelectAllFriendly()
        {
            foreach (var u in selectedUnits) u.SetSelected(false);
            selectedUnits.Clear();
            foreach (var u in allUnits)
            {
                if (u.faction == VantorFaction.Vanguard)
                {
                    u.SetSelected(true);
                    selectedUnits.Add(u);
                }
            }
            UpdateStatus();
            ShowToast($"Selected all ({selectedUnits.Count})");
        }

        private void BuildTank()
        {
            const int cost = 800;
            if (credits < cost) { ShowToast("Insufficient credits"); return; }
            credits -= cost;
            tankCount++;
            float x = -28f + (tankCount % 3) * 4.2f;
            float z = -8f - (tankCount / 3) * 4.2f;
            var t = factory.SpawnTank(new Vector3(x, 0f, z), VantorFaction.Vanguard, unitsRoot);
            allUnits.Add(t);
            SelectUnit(t, true);
            ShowToast("Deployed MBT-7 Tank (-$800)");
        }

        private void BuildBoat()
        {
            const int cost = 1100;
            if (credits < cost) { ShowToast("Insufficient credits"); return; }
            credits -= cost;
            boatCount++;
            float x = -4.5f + (boatCount % 2) * 5f;
            float z = -6f - (boatCount / 2) * 5f;
            var b = factory.SpawnGunboat(new Vector3(x, 0f, z), VantorFaction.Vanguard, unitsRoot);
            allUnits.Add(b);
            SelectUnit(b, true);
            ShowToast("Launched Corvette (-$1,100)");
        }

        private void StopSelected()
        {
            foreach (var u in selectedUnits) u.StopOrder();
            ShowToast("Hold position");
        }

        private void UpdateStatus()
        {
            if (statusText == null) return;
            statusText.text = selectedUnits.Count == 0
                ? "TAP A BLUE UNIT"
                : (selectedUnits.Count == 1 ? $"SELECTED: {selectedUnits[0].unitName}" : $"SQUAD: {selectedUnits.Count} UNITS");
        }

        private void ShowToast(string msg)
        {
            if (toastText != null) toastText.text = msg;
            toastTimer = 2.4f;
        }

        private void BuildHUD()
        {
            if (FindFirstObjectByType<EventSystem>() == null)
            {
                var es = new GameObject("EventSystem");
                es.AddComponent<EventSystem>();
                es.AddComponent<StandaloneInputModule>();
            }

            var canvasGo = new GameObject("VantorHUDCanvas");
            var canvas = canvasGo.AddComponent<Canvas>();
            canvas.renderMode = RenderMode.ScreenSpaceOverlay;
            var scaler = canvasGo.AddComponent<CanvasScaler>();
            scaler.uiScaleMode = CanvasScaler.ScaleMode.ScaleWithScreenSize;
            scaler.referenceResolution = new Vector2(1280f, 720f);
            scaler.matchWidthOrHeight = 0.5f;
            canvasGo.AddComponent<GraphicRaycaster>();

            Font font = Resources.GetBuiltinResource<Font>("LegacyRuntime.ttf");
            if (font == null) font = Font.CreateDynamicFontFromOSFont("Arial", 18);

            // Top bar
            var topBar = CreatePanel(canvasGo.transform, new Vector2(0f, 1f), new Vector2(1f, 1f), new Vector2(0f, -58f), new Vector2(0f, 0f), new Color(0.05f, 0.08f, 0.12f, 0.88f));
            CreateLabel(topBar, "VANTORIS  |  UNITY 6 POC", font, 20, TextAnchor.MiddleLeft, new Vector2(0f, 0f), new Vector2(0.35f, 1f), new Vector2(20f, 0f), new Vector2(0f, 0f), new Color(0.25f, 0.78f, 1f));
            creditsText = CreateLabel(topBar, "$ 12,500", font, 22, TextAnchor.MiddleCenter, new Vector2(0.35f, 0f), new Vector2(0.55f, 1f), Vector2.zero, Vector2.zero, new Color(1f, 0.82f, 0.28f));
            statusText = CreateLabel(topBar, "TAP A BLUE UNIT", font, 17, TextAnchor.MiddleCenter, new Vector2(0.55f, 0f), new Vector2(0.84f, 1f), Vector2.zero, Vector2.zero, Color.white);
            fpsText = CreateLabel(topBar, "60 FPS", font, 16, TextAnchor.MiddleRight, new Vector2(0.84f, 0f), new Vector2(1f, 1f), Vector2.zero, new Vector2(-18f, 0f), new Color(0.55f, 0.95f, 0.65f));

            // Right-side command sidebar (RA2 inspired, large mobile touch targets >= 56px)
            var side = CreatePanel(canvasGo.transform, new Vector2(1f, 0f), new Vector2(1f, 1f), new Vector2(-190f, 14f), new Vector2(-10f, -72f), new Color(0.06f, 0.09f, 0.13f, 0.88f));
            CreateLabel(side, "COMMAND", font, 15, TextAnchor.MiddleCenter, new Vector2(0f, 1f), new Vector2(1f, 1f), new Vector2(0f, -38f), new Vector2(0f, -6f), new Color(0.65f, 0.75f, 0.85f));

            CreateButton(side, "BUILD TANK\n$800", font, -50f, new Color(0.14f, 0.42f, 0.78f), BuildTank);
            CreateButton(side, "BUILD BOAT\n$1100", font, -138f, new Color(0.12f, 0.48f, 0.56f), BuildBoat);
            CreateButton(side, "SELECT ALL", font, -226f, new Color(0.24f, 0.30f, 0.38f), SelectAllFriendly);
            CreateButton(side, "STOP", font, -314f, new Color(0.45f, 0.20f, 0.20f), StopSelected);
            CreateButton(side, "RESET CAM", font, -402f, new Color(0.20f, 0.25f, 0.32f), () => rtsCamera.ResetView());

            // Bottom-left quick jump mini-map buttons
            var mapPanel = CreatePanel(canvasGo.transform, new Vector2(0f, 0f), new Vector2(0f, 0f), new Vector2(14f, 14f), new Vector2(214f, 134f), new Color(0.05f, 0.11f, 0.16f, 0.90f));
            CreateLabel(mapPanel, "STRAITLINE BAY", font, 12, TextAnchor.UpperCenter, new Vector2(0f, 1f), new Vector2(1f, 1f), new Vector2(0f, -24f), new Vector2(0f, -4f), new Color(0.55f, 0.82f, 0.95f));
            CreateMiniZone(mapPanel, "WEST", font, new Vector2(0.04f, 0.08f), new Vector2(0.34f, 0.76f), new Color(0.14f, 0.35f, 0.62f), () => rtsCamera.JumpTo(-30f, 0f));
            CreateMiniZone(mapPanel, "SEA", font, new Vector2(0.36f, 0.08f), new Vector2(0.64f, 0.76f), new Color(0.08f, 0.42f, 0.50f), () => rtsCamera.JumpTo(0f, 0f));
            CreateMiniZone(mapPanel, "EAST", font, new Vector2(0.66f, 0.08f), new Vector2(0.96f, 0.76f), new Color(0.58f, 0.16f, 0.18f), () => rtsCamera.JumpTo(30f, 0f));

            // Center-bottom toast
            toastText = CreateLabel(canvasGo.transform, "Tap units to select · Drag to pan · Pinch to zoom", font, 16, TextAnchor.MiddleCenter, new Vector2(0.22f, 0f), new Vector2(0.80f, 0f), new Vector2(0f, 18f), new Vector2(0f, 52f), new Color(0.92f, 0.96f, 1f));
        }

        private RectTransform CreatePanel(Transform parent, Vector2 aMin, Vector2 aMax, Vector2 oMin, Vector2 oMax, Color color)
        {
            var go = new GameObject("Panel");
            go.transform.SetParent(parent, false);
            var img = go.AddComponent<Image>();
            img.color = color;
            var rt = go.GetComponent<RectTransform>();
            rt.anchorMin = aMin; rt.anchorMax = aMax;
            rt.offsetMin = oMin; rt.offsetMax = oMax;
            return rt;
        }

        private Text CreateLabel(Transform parent, string msg, Font font, int size, TextAnchor align, Vector2 aMin, Vector2 aMax, Vector2 oMin, Vector2 oMax, Color color)
        {
            var go = new GameObject("Label");
            go.transform.SetParent(parent, false);
            var txt = go.AddComponent<Text>();
            txt.text = msg; txt.font = font; txt.fontSize = size; txt.alignment = align; txt.color = color;
            txt.raycastTarget = false;
            var rt = go.GetComponent<RectTransform>();
            rt.anchorMin = aMin; rt.anchorMax = aMax;
            rt.offsetMin = oMin; rt.offsetMax = oMax;
            return txt;
        }

        private void CreateButton(Transform parent, string label, Font font, float topOffset, Color color, UnityEngine.Events.UnityAction onClick)
        {
            var go = new GameObject("Btn_" + label.Replace("\n", "_"));
            go.transform.SetParent(parent, false);
            var img = go.AddComponent<Image>();
            img.color = color;
            var btn = go.AddComponent<Button>();
            btn.targetGraphic = img;
            btn.onClick.AddListener(onClick);
            var rt = go.GetComponent<RectTransform>();
            rt.anchorMin = new Vector2(0.08f, 1f);
            rt.anchorMax = new Vector2(0.92f, 1f);
            rt.offsetMin = new Vector2(0f, topOffset - 72f);
            rt.offsetMax = new Vector2(0f, topOffset);
            CreateLabel(rt, label, font, 16, TextAnchor.MiddleCenter, Vector2.zero, Vector2.one, Vector2.zero, Vector2.zero, Color.white);
        }

        private void CreateMiniZone(Transform parent, string label, Font font, Vector2 aMin, Vector2 aMax, Color color, UnityEngine.Events.UnityAction onClick)
        {
            var go = new GameObject("Zone_" + label);
            go.transform.SetParent(parent, false);
            var img = go.AddComponent<Image>();
            img.color = color;
            var btn = go.AddComponent<Button>();
            btn.targetGraphic = img;
            btn.onClick.AddListener(onClick);
            var rt = go.GetComponent<RectTransform>();
            rt.anchorMin = aMin; rt.anchorMax = aMax;
            rt.offsetMin = Vector2.zero; rt.offsetMax = Vector2.zero;
            CreateLabel(rt, label, font, 12, TextAnchor.MiddleCenter, Vector2.zero, Vector2.one, Vector2.zero, Vector2.zero, Color.white);
        }
    }
}
