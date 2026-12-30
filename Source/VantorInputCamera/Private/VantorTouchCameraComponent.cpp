// Copyright VANTORIS. All Rights Reserved.

#include "VantorTouchCameraComponent.h"
#include "VantorRTSCameraPawn.h"

UVantorTouchCameraComponent::UVantorTouchCameraComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UVantorTouchCameraComponent::SetInputCapturedByUI(bool bCaptured)
{
	bIsInputCapturedByUI = bCaptured;
}

AVantorRTSCameraPawn* UVantorTouchCameraComponent::GetCameraPawn() const
{
	return Cast<AVantorRTSCameraPawn>(GetOwner());
}

void UVantorTouchCameraComponent::HandleSingleFingerDrag(const FVector2D& ScreenDeltaPx, float Sensitivity)
{
	if (bIsInputCapturedByUI || ScreenDeltaPx.Size() < DragSlopPixels)
	{
		return;
	}
	if (AVantorRTSCameraPawn* CamPawn = GetCameraPawn())
	{
		// Invert drag so pulling terrain feels natural under the finger on Android.
		const float CmPerPixel = 18.0f * FMath::Max(0.25f, Sensitivity);
		CamPawn->AddPanDeltaWorldXY(FVector2D(ScreenDeltaPx.Y * CmPerPixel, -ScreenDeltaPx.X * CmPerPixel));
	}
}

void UVantorTouchCameraComponent::HandleTwoFingerPinch(float PinchDeltaNormalized, float Sensitivity)
{
	if (bIsInputCapturedByUI || FMath::IsNearlyZero(PinchDeltaNormalized))
	{
		return;
	}
	if (AVantorRTSCameraPawn* CamPawn = GetCameraPawn())
	{
		CamPawn->AddZoomDelta(PinchDeltaNormalized * FMath::Max(0.25f, Sensitivity));
	}
}

void UVantorTouchCameraComponent::HandleTwoFingerTwistDegrees(float TwistDeltaDegrees)
{
	if (bIsInputCapturedByUI || FMath::IsNearlyZero(TwistDeltaDegrees))
	{
		return;
	}
	if (AVantorRTSCameraPawn* CamPawn = GetCameraPawn())
	{
		CamPawn->AddYawDeltaDegrees(TwistDeltaDegrees);
	}
}
