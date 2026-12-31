using UnityEngine;

namespace Vantor.UnityPOC
{
    /// <summary>
    /// Selectable 3D military RTS unit (tank, gunboat, or recon helicopter) with
    /// smooth domain-constrained movement, turret rotation, and selection ring.
    /// </summary>
    public class VantorUnit : MonoBehaviour
    {
        public string unitName = "Unit";
        public VantorDomain domain = VantorDomain.Ground;
        public VantorFaction faction = VantorFaction.Vanguard;
        public float moveSpeed = 7.5f;
        public float turnSpeed = 240f;
        public float cruiseAltitude = 0f;

        public Transform turretTransform;
        public Transform rotorTransform;
        public GameObject selectionRing;

        private Vector3 targetPos;
        private bool hasOrder;
        private float bobPhase;

        public bool IsSelected { get; private set; }

        private void Start()
        {
            targetPos = transform.position;
            bobPhase = Random.Range(0f, Mathf.PI * 2f);
            SetSelected(false);
        }

        public void SetSelected(bool selected)
        {
            IsSelected = selected;
            if (selectionRing != null) selectionRing.SetActive(selected);
        }

        public bool TryOrderMove(Vector3 worldPos)
        {
            if (faction != VantorFaction.Vanguard) return false;
            if (!VantorTerrainBuilder.CanTraverse(domain, worldPos.x, worldPos.z)) return false;

            float y = domain == VantorDomain.Air
                ? cruiseAltitude
                : (domain == VantorDomain.Naval ? VantorTerrainBuilder.WaterLevel + 0.1f : VantorTerrainBuilder.SampleGroundOrBridgeY(worldPos.x, worldPos.z));

            targetPos = new Vector3(worldPos.x, y, worldPos.z);
            hasOrder = true;
            return true;
        }

        public void StopOrder()
        {
            hasOrder = false;
        }

        private void Update()
        {
            if (rotorTransform != null)
            {
                rotorTransform.Rotate(0f, 920f * Time.deltaTime, 0f, Space.Self);
            }

            if (hasOrder)
            {
                Vector3 to = new Vector3(targetPos.x - transform.position.x, 0f, targetPos.z - transform.position.z);
                float dist = to.magnitude;
                if (dist > 0.35f)
                {
                    Vector3 dir = to / dist;
                    Quaternion wantRot = Quaternion.LookRotation(dir, Vector3.up);
                    transform.rotation = Quaternion.RotateTowards(transform.rotation, wantRot, turnSpeed * Time.deltaTime);

                    Vector3 next = transform.position + dir * Mathf.Min(moveSpeed * Time.deltaTime, dist);
                    if (domain == VantorDomain.Ground)
                    {
                        if (VantorTerrainBuilder.CanTraverse(domain, next.x, next.z))
                            next.y = VantorTerrainBuilder.SampleGroundOrBridgeY(next.x, next.z);
                        else
                        {
                            hasOrder = false;
                            next = transform.position;
                        }
                    }
                    else if (domain == VantorDomain.Naval)
                    {
                        if (VantorTerrainBuilder.CanTraverse(domain, next.x, next.z))
                            next.y = VantorTerrainBuilder.WaterLevel + 0.1f + Mathf.Sin(Time.time * 2.2f + bobPhase) * 0.08f;
                        else
                        {
                            hasOrder = false;
                            next = transform.position;
                        }
                    }
                    else
                    {
                        next.y = cruiseAltitude + Mathf.Sin(Time.time * 2.6f + bobPhase) * 0.2f;
                    }
                    transform.position = next;

                    if (turretTransform != null)
                    {
                        turretTransform.rotation = Quaternion.RotateTowards(turretTransform.rotation, wantRot, turnSpeed * 1.4f * Time.deltaTime);
                    }
                }
                else
                {
                    hasOrder = false;
                }
            }
            else if (domain == VantorDomain.Naval)
            {
                Vector3 p = transform.position;
                p.y = VantorTerrainBuilder.WaterLevel + 0.1f + Mathf.Sin(Time.time * 2.0f + bobPhase) * 0.07f;
                transform.position = p;
            }
            else if (domain == VantorDomain.Air)
            {
                Vector3 p = transform.position;
                p.y = cruiseAltitude + Mathf.Sin(Time.time * 2.4f + bobPhase) * 0.22f;
                transform.position = p;
            }
        }
    }
}
