#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "AviHangarPawn.generated.h"

class UCameraComponent;

UCLASS()
class AVIASSEMBLY_API AAviHangarPawn : public APawn
{
	GENERATED_BODY()

public:
	AAviHangarPawn();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void AddMoveForward(float Value);
	void AddMoveRight(float Value);
	void AddMoveUp(float Value);
	void AddLookYaw(float Value);
	void AddLookPitch(float Value);
	void SetLookEnabled(bool bEnabled);

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;

private:
	float MoveForward = 0.f;
	float MoveRight = 0.f;
	float MoveUp = 0.f;
	bool bLookEnabled = false;
};
