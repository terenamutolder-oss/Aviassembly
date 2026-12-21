#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "AviTypes.h"
#include "AviPlayerController.generated.h"

UCLASS()
class AVIASSEMBLY_API AAviPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AAviPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void PlayerTick(float DeltaTime) override;

private:
	void OnLeftClick();
	void OnRightPressed();
	void OnRightReleased();
	void OnRotate();
	void OnMirror();
	void OnUndo();
	void OnPaint();
	void OnDelete();
	void OnBrakePressed();
	void OnBrakeReleased();
	void OnGear();
	void OnCamera();
	void OnAutoSteer();
	void OnScoop();
	void OnDrop();
	void OnPause();

	void Pitch(float Value);
	void Roll(float Value);
	void Yaw(float Value);
	void Throttle(float Value);
	void LookYaw(float Value);
	void LookPitch(float Value);
	void HangarForward(float Value);
	void HangarRight(float Value);
	void HangarUp(float Value);

	FAviFlightInput FlightInput;
	bool bBrake = false;
	bool bGearDown = true;
};
