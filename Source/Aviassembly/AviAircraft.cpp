#include "AviAircraft.h"
#include "AviVisuals.h"
#include "AviGameMode.h"
#include "AviWorldBuilder.h"
#include "Camera/CameraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/SpringArmComponent.h"

AAviAircraft::AAviAircraft()
{
	PrimaryActorTick.bCanEverTick = true;

	USphereComponent* Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Root"));
	Sphere->InitSphereRadius(40.f);
	Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RootComponent = Sphere;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 900.f;
	SpringArm->bDoCollisionTest = false;
	SpringArm->SetRelativeRotation(FRotator(-12.f, 0.f, 0.f));
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 6.f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
}

void AAviAircraft::Assemble(const FAviAircraftDesign& InDesign, float InCargoKg, AAviWorldBuilder* World, const FVector& Start, float RunwayYaw)
{
	Design = InDesign;
	CargoKg = InCargoKg;
	WorldBuilder = World;
	Stats = Design.ComputeStats(0.f, CargoKg);
	Stats = Design.ComputeStats(Stats.FuelCapacity, CargoKg);
	FAviFlightModel::ResetOnRunway(State, Stats, Start, RunwayYaw);
	SetActorLocationAndRotation(State.Position, State.Rotation);
	RebuildMeshes();
}

void AAviAircraft::RebuildMeshes()
{
	FAviVisuals::ClearMeshes(PartMeshes);
	const FVector Origin = Stats.CenterOfMassCells;
	for (const FAviPlacedPart& Part : Design.GetParts())
	{
		if (UStaticMeshComponent* Mesh = FAviVisuals::SpawnPartMesh(this, RootComponent, Part, Origin, false))
		{
			PartMeshes.Add(Mesh);
		}
	}
}

void AAviAircraft::SetFlightInput(const FAviFlightInput& InInput)
{
	Input = InInput;
}

void AAviAircraft::ToggleCamera()
{
	bNoseCamera = !bNoseCamera;
	if (bNoseCamera)
	{
		SpringArm->TargetArmLength = 80.f;
		SpringArm->SetRelativeRotation(FRotator(-4.f, 0.f, 0.f));
		SpringArm->bEnableCameraLag = false;
	}
	else
	{
		SpringArm->TargetArmLength = 900.f;
		SpringArm->SetRelativeRotation(FRotator(-12.f, 0.f, 0.f));
		SpringArm->bEnableCameraLag = true;
	}
}

void AAviAircraft::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!WorldBuilder)
	{
		return;
	}
	if (const AAviGameMode* Mode = GetWorld() ? GetWorld()->GetAuthGameMode<AAviGameMode>() : nullptr)
	{
		if (Mode->Phase == EAviGamePhase::Paused || Mode->Phase == EAviGamePhase::Result)
		{
			return;
		}
	}

	Stats = Design.ComputeStats(State.Fuel, CargoKg + State.Water);
	const FAviGroundSample Ground = WorldBuilder->SampleGround(State.Position);
	FAviFlightModel::Step(State, Stats, Input, Ground, DeltaSeconds);
	SetActorLocationAndRotation(State.Position, State.Rotation, false, nullptr, ETeleportType::TeleportPhysics);

	if (State.bCrashed)
	{
		for (UStaticMeshComponent* Mesh : PartMeshes)
		{
			if (Mesh)
			{
				Mesh->SetRelativeRotation(Mesh->GetRelativeRotation() + FRotator(20.f, 35.f, 10.f) * DeltaSeconds);
			}
		}
	}
}
