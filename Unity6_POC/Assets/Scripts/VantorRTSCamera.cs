using UnityEngine;
using UnityEngine.EventSystems;

namespace Vantor.UnityPOC
{
    /// <summary>
    /// Angled tactical RTS camera with landscape mobile touch pan/pinch zoom
    /// and mouse/keyboard fallback. Strictly blocks drags starting over UI.
    /// </summary>
    public class VantorRTSCamera : MonoBehaviour
    {
        public float minDistance = 24f;
        public float maxDistance = 92f;
        public float pitchDegrees = 52f;
        public float yawDegrees = 0f;

        private Vector3 focusPoint = new Vector3(-16f, 0f, 0f);
        private float targetDistance = 54f;
        private float currentDistance = 54f;
        private Vector3 currentFocus = new Vector3(-16f, 0f, 0f);

        private Vector2 lastPanPos;
        private bool isPanning;
        private bool dragMoved;
        private float lastPinchDist;

        public Vector3 FocusPoint => focusPoint;

        public void ResetView()
        {
            focusPoint = new Vector3(-16f, 0f, 0f);
            targetDistance = 54f;
            yawDegrees = 0f;
        }

        public void JumpTo(float worldX, float worldZ)
        {
            focusPoint = ClampFocus(new Vector3(worldX, 0f, worldZ));
        }

        public bool ConsumeTap(out Vector2 screenPos)
        {
            screenPos = Vector2.zero;
            if (Input.touchCount == 1)
            {
                Touch t = Input.GetTouch(0);
                if (t.phase == TouchPhase.Ended && !dragMoved && !IsPointerOverUI(t.fingerId))
                {
                    screenPos = t.position;
                    return true;
                }
            }
            if (Input.GetMouseButtonUp(0) && !dragMoved && !IsPointerOverUI(-1))
            {
                screenPos = Input.mousePosition;
                return true;
            }
            return false;
        }

        private bool IsPointerOverUI(int fingerId)
        {
            if (EventSystem.current == null) return false;
            return fingerId >= 0
                ? EventSystem.current.IsPointerOverGameObject(fingerId)
                : EventSystem.current.IsPointerOverGameObject();
        }

        private Vector3 ClampFocus(Vector3 p)
        {
            p.x = Mathf.Clamp(p.x, -46f, 46f);
            p.z = Mathf.Clamp(p.z, -34f, 34f);
            p.y = 0f;
            return p;
        }

        private void Update()
        {
            HandleTouch();
            HandleMouseAndKeys();

            currentFocus = Vector3.Lerp(currentFocus, focusPoint, Time.deltaTime * 10f);
            currentDistance = Mathf.Lerp(currentDistance, targetDistance, Time.deltaTime * 10f);

            Quaternion rot = Quaternion.Euler(pitchDegrees, yawDegrees, 0f);
            Vector3 offset = rot * new Vector3(0f, 0f, -currentDistance);
            transform.position = currentFocus + offset;
            transform.rotation = rot;
        }

        private void HandleTouch()
        {
            if (Input.touchCount == 2)
            {
                Touch a = Input.GetTouch(0);
                Touch b = Input.GetTouch(1);
                float dist = Vector2.Distance(a.position, b.position);
                if (a.phase == TouchPhase.Began || b.phase == TouchPhase.Began)
                {
                    lastPinchDist = dist;
                    dragMoved = true;
                }
                else
                {
                    float delta = lastPinchDist - dist;
                    targetDistance = Mathf.Clamp(targetDistance + delta * 0.12f, minDistance, maxDistance);
                    lastPinchDist = dist;
                }
                isPanning = false;
                return;
            }

            if (Input.touchCount == 1)
            {
                Touch t = Input.GetTouch(0);
                if (t.phase == TouchPhase.Began)
                {
                    isPanning = !IsPointerOverUI(t.fingerId);
                    lastPanPos = t.position;
                    dragMoved = false;
                }
                else if (t.phase == TouchPhase.Moved && isPanning)
                {
                    Vector2 d = t.position - lastPanPos;
                    if (d.magnitude > 8f) dragMoved = true;
                    if (dragMoved)
                    {
                        PanByScreenDelta(d);
                        lastPanPos = t.position;
                    }
                }
                else if (t.phase == TouchPhase.Ended || t.phase == TouchPhase.Canceled)
                {
                    isPanning = false;
                }
            }
        }

        private void HandleMouseAndKeys()
        {
            if (Input.touchCount > 0) return;

            if (Input.GetMouseButtonDown(0))
            {
                isPanning = !IsPointerOverUI(-1);
                lastPanPos = Input.mousePosition;
                dragMoved = false;
            }
            else if (Input.GetMouseButton(0) && isPanning)
            {
                Vector2 cur = Input.mousePosition;
                Vector2 d = cur - lastPanPos;
                if (d.magnitude > 8f) dragMoved = true;
                if (dragMoved)
                {
                    PanByScreenDelta(d);
                    lastPanPos = cur;
                }
            }
            else if (Input.GetMouseButtonUp(0))
            {
                isPanning = false;
            }

            float scroll = Input.mouseScrollDelta.y;
            if (Mathf.Abs(scroll) > 0.01f)
            {
                targetDistance = Mathf.Clamp(targetDistance - scroll * 4.5f, minDistance, maxDistance);
            }

            float kx = Input.GetAxisRaw("Horizontal");
            float kz = Input.GetAxisRaw("Vertical");
            if (Mathf.Abs(kx) > 0.01f || Mathf.Abs(kz) > 0.01f)
            {
                Quaternion yaw = Quaternion.Euler(0f, yawDegrees, 0f);
                Vector3 move = yaw * new Vector3(kx, 0f, kz) * (targetDistance * 0.8f * Time.deltaTime);
                focusPoint = ClampFocus(focusPoint + move);
            }
        }

        private void PanByScreenDelta(Vector2 delta)
        {
            float scale = targetDistance * 0.00145f;
            Quaternion yaw = Quaternion.Euler(0f, yawDegrees, 0f);
            Vector3 move = yaw * new Vector3(-delta.x * scale, 0f, -delta.y * scale * 1.15f);
            focusPoint = ClampFocus(focusPoint + move);
        }
    }
}
