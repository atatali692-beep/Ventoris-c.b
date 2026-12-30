// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "VantorWorldTypes.h"

/**
 * Pure deterministic math utilities guaranteeing 1:1 correspondence between
 * the rectangular 3D battlefield and the tactical minimap (Section 8 & 21).
 */
namespace VantorMinimapMath
{
	/** Converts world XY (centimeters) to normalized minimap UV in [0, 1]. */
	inline FVector2D WorldCmToMinimapUV(const FVector2D& WorldXYCm, const FVantorMapBounds& Bounds)
	{
		const double SafeX = FMath::Max(1.0, static_cast<double>(Bounds.SizeXCm));
		const double SafeY = FMath::Max(1.0, static_cast<double>(Bounds.SizeYCm));
		const double U = FMath::Clamp((WorldXYCm.X - Bounds.OriginXCm) / SafeX, 0.0, 1.0);
		const double V = FMath::Clamp((WorldXYCm.Y - Bounds.OriginYCm) / SafeY, 0.0, 1.0);
		return FVector2D(U, V);
	}

	/** Converts normalized minimap UV in [0, 1] back to world XY (centimeters). */
	inline FVector2D MinimapUVToWorldCm(const FVector2D& UV, const FVantorMapBounds& Bounds)
	{
		const double ClampedU = FMath::Clamp(UV.X, 0.0, 1.0);
		const double ClampedV = FMath::Clamp(UV.Y, 0.0, 1.0);
		const double WorldX = Bounds.OriginXCm + ClampedU * static_cast<double>(Bounds.SizeXCm);
		const double WorldY = Bounds.OriginYCm + ClampedV * static_cast<double>(Bounds.SizeYCm);
		return FVector2D(WorldX, WorldY);
	}

	/** Converts world XY (cm) to integer grid cell coordinate, clamped inside map. */
	inline FIntPoint WorldCmToCell(const FVector2D& WorldXYCm, const FVantorMapBounds& Bounds)
	{
		const int32 W = Bounds.GetGridWidth();
		const int32 H = Bounds.GetGridHeight();
		if (W <= 0 || H <= 0 || Bounds.CellSizeCm <= 0)
		{
			return FIntPoint::ZeroValue;
		}
		const int32 GX = FMath::FloorToInt((WorldXYCm.X - Bounds.OriginXCm) / static_cast<double>(Bounds.CellSizeCm));
		const int32 GY = FMath::FloorToInt((WorldXYCm.Y - Bounds.OriginYCm) / static_cast<double>(Bounds.CellSizeCm));
		return FIntPoint(FMath::Clamp(GX, 0, W - 1), FMath::Clamp(GY, 0, H - 1));
	}

	/** Returns the center world XY (cm) of an integer grid cell. */
	inline FVector2D CellToWorldCenterCm(const FIntPoint& Cell, const FVantorMapBounds& Bounds)
	{
		const double Half = static_cast<double>(Bounds.CellSizeCm) * 0.5;
		return FVector2D(
			Bounds.OriginXCm + static_cast<double>(Cell.X) * Bounds.CellSizeCm + Half,
			Bounds.OriginYCm + static_cast<double>(Cell.Y) * Bounds.CellSizeCm + Half);
	}

	/** Clamps camera focus target so the visible ground footprint stays inside map bounds. */
	inline FVector2D ClampCameraTargetToBounds(
		const FVector2D& DesiredTargetCm,
		const FVantorMapBounds& Bounds,
		const FVector2D& HalfVisibleExtentCm)
	{
		const double MinX = Bounds.OriginXCm + FMath::Min(HalfVisibleExtentCm.X, Bounds.SizeXCm * 0.45);
		const double MaxX = Bounds.OriginXCm + Bounds.SizeXCm - FMath::Min(HalfVisibleExtentCm.X, Bounds.SizeXCm * 0.45);
		const double MinY = Bounds.OriginYCm + FMath::Min(HalfVisibleExtentCm.Y, Bounds.SizeYCm * 0.45);
		const double MaxY = Bounds.OriginYCm + Bounds.SizeYCm - FMath::Min(HalfVisibleExtentCm.Y, Bounds.SizeYCm * 0.45);
		return FVector2D(FMath::Clamp(DesiredTargetCm.X, MinX, MaxX), FMath::Clamp(DesiredTargetCm.Y, MinY, MaxY));
	}
}
