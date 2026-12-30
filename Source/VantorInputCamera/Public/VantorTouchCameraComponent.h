// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VantorTouchCameraComponent.generated.h"

class AVantorRTSCameraPawn;

/**
 * Mobile touch gesture scaffold strictly separating UI capture from camera movement.
 * Stage 4 extends this priority stack with unit tap/box selection; Stage 6 locks
 * bIsInputCapturedByUI during production sidebar scrolling to prevent misclicks.
 */
UCLASS(ClassGroup = (Vantor), meta = (BlueprintSpawnableComponent))
class VANTORINPUTCAMERA_API UVantorTouchCameraComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UVantorTouchCameraComponent();

	/** Called by UI overlays (Sidebar, Minimap, Modals) to immediately block camera gestures. */
	UFUNCTION(BlueprintCallable, Category = "Vantor|Input")
	void SetInputCapturedByUI(bool bCaptured);

	UFUNCTION(BlueprintPure, Category = "Vantor|Input")
	bool IsInputCapturedByUI() const { return bIsInputCapturedByUI; }

	UFUNCTION(BlueprintCallable, Category = "Vantor|Input")
	void HandleSingleFingerDrag(const FVector2D& ScreenDeltaPx, float Sensitivity = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Input")
	void HandleTwoFingerPinch(float PinchDeltaNormalized, float Sensitivity = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Input")
	void HandleTwoFingerTwistDegrees(float TwistDeltaDegrees);

	// Minimum screen pixel movement before a touch becomes a camera pan (prevents accidental tap-pans).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Input")
	float DragSlopPixels = 10.0f;

private:
	AVantorRTSCameraPawn* GetCameraPawn() const;

	bool bIsInputCapturedByUI = false;
};
