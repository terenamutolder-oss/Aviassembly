#pragma once

#include "CoreMinimal.h"
#include "AviTypes.generated.h"

UENUM(BlueprintType)
enum class EAviPartKind : uint8
{
	Cockpit,
	Fuselage,
	Wing,
	Tail,
	Engine,
	Fuel,
	Cargo,
	Gear,
	Pontoon,
	Utility
};

UENUM(BlueprintType)
enum class EAviGamePhase : uint8
{
	MainMenu,
	Hangar,
	Flight,
	Paused,
	Result
};

UENUM(BlueprintType)
enum class EAviPlayMode : uint8
{
	Campaign,
	Creative,
	Hard
};

UENUM(BlueprintType)
enum class EAviCargoKind : uint8
{
	Standard,
	Fragile,
	Perishable,
	Heavy,
	Water
};

USTRUCT(BlueprintType)
struct FAviPartDef
{
	GENERATED_BODY()

	UPROPERTY() FName Id;
	UPROPERTY() FString DisplayName;
	UPROPERTY() EAviPartKind Kind = EAviPartKind::Fuselage;
	UPROPERTY() int32 Tier = 0;
	UPROPERTY() int32 Cost = 0;
	UPROPERTY() float MassKg = 10.f;
	UPROPERTY() FIntVector Size = FIntVector(1, 1, 1);
	UPROPERTY() float WingArea = 0.f;
	UPROPERTY() float ThrustN = 0.f;
	UPROPERTY() float FuelCapacity = 0.f;
	UPROPERTY() float FuelBurn = 0.f;
	UPROPERTY() float CargoKg = 0.f;
	UPROPERTY() float WheelFriction = 0.f;
	UPROPERTY() bool bRetractable = false;
	UPROPERTY() bool bAfterburner = false;
	UPROPERTY() float OptimalSpeed = 35.f;
	UPROPERTY() FLinearColor Color = FLinearColor::White;
	UPROPERTY() FVector MeshScale = FVector(1.f, 1.f, 1.f);
	UPROPERTY() FName MeshShape = TEXT("Cube");
};

USTRUCT(BlueprintType)
struct FAviPlacedPart
{
	GENERATED_BODY()

	UPROPERTY() FName PartId;
	UPROPERTY() FIntVector Cell = FIntVector::ZeroValue;
	UPROPERTY() int32 YawSteps = 0;
	UPROPERTY() FLinearColor Paint = FLinearColor::White;
};

USTRUCT(BlueprintType)
struct FAviAircraftStats
{
	GENERATED_BODY()

	UPROPERTY() float DryMassKg = 0.f;
	UPROPERTY() float FuelMassKg = 0.f;
	UPROPERTY() float CargoMassKg = 0.f;
	UPROPERTY() float TotalMassKg = 0.f;
	UPROPERTY() float WingArea = 0.f;
	UPROPERTY() float MaxThrustN = 0.f;
	UPROPERTY() float FuelCapacity = 0.f;
	UPROPERTY() float FuelBurn = 0.f;
	UPROPERTY() float CargoCapacityKg = 0.f;
	UPROPERTY() float ControlPower = 0.f;
	UPROPERTY() float WheelFriction = 0.f;
	UPROPERTY() int32 WheelCount = 0;
	UPROPERTY() int32 PontoonCount = 0;
	UPROPERTY() int32 EngineCount = 0;
	UPROPERTY() int32 CockpitCount = 0;
	UPROPERTY() bool bHasRetractableGear = false;
	UPROPERTY() bool bHasAfterburner = false;
	UPROPERTY() bool bHasCamera = false;
	UPROPERTY() float OptimalSpeed = 35.f;
	UPROPERTY() float StallSpeedMs = 0.f;
	UPROPERTY() float EstimatedRangeKm = 0.f;
	UPROPERTY() FVector CenterOfMassCells = FVector::ZeroVector;
};

USTRUCT(BlueprintType)
struct FAviFlightInput
{
	GENERATED_BODY()

	UPROPERTY() float Pitch = 0.f;
	UPROPERTY() float Roll = 0.f;
	UPROPERTY() float Yaw = 0.f;
	UPROPERTY() float ThrottleDelta = 0.f;
	UPROPERTY() bool bBrake = false;
	UPROPERTY() bool bAutoSteer = true;
	UPROPERTY() bool bGearDown = true;
	UPROPERTY() bool bHardMode = false;
};

USTRUCT(BlueprintType)
struct FAviFlightState
{
	GENERATED_BODY()

	UPROPERTY() FVector Position = FVector::ZeroVector;
	UPROPERTY() FVector Velocity = FVector::ZeroVector;
	UPROPERTY() FRotator Rotation = FRotator::ZeroRotator;
	UPROPERTY() FVector AngularVelocity = FVector::ZeroVector;
	UPROPERTY() float Throttle = 0.f;
	UPROPERTY() float Fuel = 0.f;
	UPROPERTY() float Water = 0.f;
	UPROPERTY() bool bOnGround = true;
	UPROPERTY() bool bOnWater = false;
	UPROPERTY() bool bCrashed = false;
	UPROPERTY() bool bPropBroken = false;
	UPROPERTY() float AirspeedMs = 0.f;
	UPROPERTY() float AltitudeM = 0.f;
	UPROPERTY() float VerticalSpeedMs = 0.f;
	UPROPERTY() float AngleOfAttackDeg = 0.f;
	UPROPERTY() bool bStalled = false;
	UPROPERTY() float LastImpactMs = 0.f;
};

USTRUCT(BlueprintType)
struct FAviAirport
{
	GENERATED_BODY()

	UPROPERTY() FName Id;
	UPROPERTY() FString DisplayName;
	UPROPERTY() FString Biome;
	UPROPERTY() FVector Location = FVector::ZeroVector;
	UPROPERTY() float RunwayYaw = 0.f;
	UPROPERTY() float IslandRadius = 18000.f;
	UPROPERTY() float IslandHeight = 400.f;
	UPROPERTY() FLinearColor GroundColor = FLinearColor(0.25f, 0.45f, 0.2f);
};

USTRUCT(BlueprintType)
struct FAviMission
{
	GENERATED_BODY()

	UPROPERTY() FString Id;
	UPROPERTY() FString Title;
	UPROPERTY() FName FromAirport;
	UPROPERTY() FName ToAirport;
	UPROPERTY() EAviCargoKind Cargo = EAviCargoKind::Standard;
	UPROPERTY() float CargoKg = 40.f;
	UPROPERTY() int32 Reward = 200;
	UPROPERTY() float TimeLimitSec = 0.f;
	UPROPERTY() bool bFirefight = false;
	UPROPERTY() FVector FireLocation = FVector::ZeroVector;
	UPROPERTY() bool bAccepted = false;
	UPROPERTY() bool bCompleted = false;
	UPROPERTY() bool bFailed = false;
	UPROPERTY() float ElapsedSec = 0.f;
};

namespace AviGrid
{
	constexpr float CellSize = 100.f;
	constexpr float HangarDeckZ = 520.f;
}
