#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AviTypes.h"
#include "AviAircraftDesign.h"
#include "AviFlightModel.h"
#include "AviAircraft.generated.h"

class USpringArmComponent;
class UCameraComponent;
class AAviWorldBuilder;

UCLASS()
class AVIASSEMBLY_API AAviAircraft : public APawn
{
	GENERATED_BODY()

public:
	AAviAircraft();

	virtual void Tick(float DeltaSeconds) override;

	void Assemble(const FAviAircraftDesign& Design, float CargoKg, AAviWorldBuilder* World, const FVector& Start, float RunwayYaw);
	void SetFlightInput(const FAviFlightInput& Input);
	void ToggleCamera();
	const FAviFlightState& GetState() const { return State; }
	const FAviAircraftStats& GetStats() const { return Stats; }
	FAviFlightState& MutableState() { return State; }
	bool IsCrashed() const { return State.bCrashed; }

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;

private:
	void RebuildMeshes();

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> PartMeshes;

	UPROPERTY()
	TObjectPtr<AAviWorldBuilder> WorldBuilder;

	FAviAircraftDesign Design;
	FAviAircraftStats Stats;
	FAviFlightState State;
	FAviFlightInput Input;
	float CargoKg = 0.f;
	bool bNoseCamera = false;
};
