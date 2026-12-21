#include "AviHangarPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"

AAviHangarPawn::AAviHangarPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	USphereComponent* Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Root"));
	Sphere->InitSphereRadius(20.f);
	Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RootComponent = Sphere;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(RootComponent);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bLookEnabled = true;
}

void AAviHangarPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AAviHangarPawn::AddMoveForward(float Value) { MoveForward = Value; }
void AAviHangarPawn::AddMoveRight(float Value) { MoveRight = Value; }
void AAviHangarPawn::AddMoveUp(float Value) { MoveUp = Value; }

void AAviHangarPawn::AddLookYaw(float Value)
{
	if (bLookEnabled)
	{
		AddActorWorldRotation(FRotator(0.f, Value * 1.6f, 0.f));
	}
}

void AAviHangarPawn::AddLookPitch(float Value)
{
	if (bLookEnabled)
	{
		FRotator Rot = GetActorRotation();
		Rot.Pitch = FMath::Clamp(Rot.Pitch + Value * 1.6f, -80.f, 80.f);
		Rot.Roll = 0.f;
		SetActorRotation(Rot);
	}
}

void AAviHangarPawn::SetLookEnabled(bool bEnabled)
{
	bLookEnabled = bEnabled;
}

void AAviHangarPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const FRotator YawRot(0.f, GetActorRotation().Yaw, 0.f);
	const FVector Delta =
		YawRot.RotateVector(FVector(MoveForward, MoveRight, 0.f)) * 1800.f * DeltaSeconds
		+ FVector(0.f, 0.f, MoveUp) * 1400.f * DeltaSeconds;
	AddActorWorldOffset(Delta, false);
}
