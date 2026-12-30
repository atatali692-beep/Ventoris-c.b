// VANTORIS — Custom Android Mobile Water Shader Math (Reference HLSL)
// Replaces UE5 Single Layer Water plugin (expensive + buggy on Mali/low Adreno GPUs).
//
// Wave parameters MUST remain synced with AVantorWaterSurfaceActor::SampleWaveHeightCm():
//   WaveAmplitudeCm = 14.0
//   WaveFrequency   = 0.0022
//   WaveSpeed       = 1.35
//
// Android Material Graph Usage:
//   Blend Mode: Opaque (Low tier) or Simple Translucent (Mid/High tier)
//   Shading Model: Default Lit
//   Inputs: WorldXY (cm), Time (s), DepthMask01 (0=coast, 1=deep trench), WaveEnable (0/1), FoamEnable (0/1)

float VantorComputeWaterHeightCm(float2 WorldXYCm, float TimeSec, float AmplitudeCm, float Frequency, float Speed, float WaveEnable)
{
    float PhaseA = (WorldXYCm.x * 0.85 + WorldXYCm.y * 0.52) * Frequency + TimeSec * Speed;
    float PhaseB = (WorldXYCm.x * -0.41 + WorldXYCm.y * 0.91) * (Frequency * 1.65) - TimeSec * (Speed * 0.82);
    float Displacement = AmplitudeCm * (0.65 * sin(PhaseA) + 0.35 * sin(PhaseB));
    return Displacement * WaveEnable;
}

float3 VantorComputeWaterColor(float DepthMask01, float FoamEnable, float TimeSec, float2 WorldXYCm)
{
    float3 ShallowColor = float3(0.055, 0.245, 0.310); // Turquoise coastal shelf
    float3 DeepColor    = float3(0.014, 0.058, 0.115); // Deep submarine trench navy
    float3 BaseColor    = lerp(ShallowColor, DeepColor, saturate(DepthMask01));

    // Cheap animated coastal foam band without real-time SceneDepth texture fetch on mobile.
    float ShoreBand = 1.0 - smoothstep(0.02, 0.14, DepthMask01);
    float FoamPulse = 0.5 + 0.5 * sin(WorldXYCm.x * 0.012 + WorldXYCm.y * 0.008 - TimeSec * 2.1);
    float FoamMask  = saturate(ShoreBand * FoamPulse * 1.35) * FoamEnable;
    return lerp(BaseColor, float3(0.76, 0.86, 0.91), FoamMask);
}
