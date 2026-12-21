#include "AviWorldBuilder.h"
#include "Components/StaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/SkyAtmosphere.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AAviWorldBuilder::AAviWorldBuilder()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

UStaticMeshComponent* AAviWorldBuilder::AddMesh(const FVector& Location, const FRotator& Rotation, const FVector& Scale, const FLinearColor& Color, const TCHAR* Shape)
{
	const FString Path = FString::Printf(TEXT("/Engine/BasicShapes/%s.%s"), Shape, Shape);
	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *Path);
	UStaticMeshComponent* Comp = NewObject<UStaticMeshComponent>(this);
	Comp->SetupAttachment(RootComponent);
	Comp->SetStaticMesh(Mesh);
	Comp->SetWorldLocation(Location);
	Comp->SetWorldRotation(Rotation);
	Comp->SetWorldScale3D(Scale);
	Comp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Comp->SetCollisionProfileName(TEXT("BlockAll"));
	Comp->RegisterComponent();

	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Base, this);
		Mid->SetVectorParameterValue(TEXT("Color"), Color);
		Comp->SetMaterial(0, Mid);
	}

	Meshes.Add(Comp);
	return Comp;
}

void AAviWorldBuilder::SpawnLighting()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0.f, 0.f, 4000.f), FRotator(-42.f, 35.f, 0.f), Params))
	{
		if (UDirectionalLightComponent* Light = Cast<UDirectionalLightComponent>(Sun->GetLightComponent()))
		{
			Light->SetMobility(EComponentMobility::Movable);
			Light->SetIntensity(8.f);
			Light->SetAtmosphereSunLight(true);
		}
	}

	World->SpawnActor<ASkyAtmosphere>(FVector::ZeroVector, FRotator::ZeroRotator, Params);

	if (ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator, Params))
	{
		if (USkyLightComponent* Light = Sky->GetLightComponent())
		{
			Light->SetMobility(EComponentMobility::Movable);
			Light->SetIntensity(1.1f);
			Light->bRealTimeCapture = true;
		}
	}

	if (AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>(FVector::ZeroVector, FRotator::ZeroRotator, Params))
	{
		if (UExponentialHeightFogComponent* FogComp = Fog->GetComponent())
		{
			FogComp->SetFogDensity(0.012f);
			FogComp->SetFogHeightFalloff(0.15f);
		}
	}
}

void AAviWorldBuilder::SpawnAirport(const FAviAirport& Airport)
{
	AddMesh(
		Airport.Location + FVector(0.f, 0.f, Airport.IslandHeight * 0.5f),
		FRotator::ZeroRotator,
		FVector(Airport.IslandRadius / 50.f, Airport.IslandRadius / 50.f, Airport.IslandHeight / 50.f),
		Airport.GroundColor,
		TEXT("Cylinder"));

	const FRotator RunwayRot(0.f, Airport.RunwayYaw, 0.f);
	AddMesh(
		Airport.Location + FVector(0.f, 0.f, Airport.IslandHeight + 8.f),
		RunwayRot,
		FVector(180.f, 18.f, 0.12f),
		FLinearColor(0.12f, 0.12f, 0.13f),
		TEXT("Cube"));

	AddMesh(
		Airport.Location + FVector(0.f, 0.f, Airport.IslandHeight + 40.f) + RunwayRot.RotateVector(FVector(0.f, 700.f, 0.f)),
		RunwayRot,
		FVector(4.f, 3.f, 1.6f),
		FLinearColor(0.55f, 0.55f, 0.58f),
		TEXT("Cube"));
}

void AAviWorldBuilder::BuildWorld()
{
	Airports.Reset();

	auto AddAirport = [this](const TCHAR* Id, const TCHAR* Name, const TCHAR* Biome, FVector Loc, float Yaw, float Radius, float Height, FLinearColor Color)
	{
		FAviAirport Airport;
		Airport.Id = Id;
		Airport.DisplayName = Name;
		Airport.Biome = Biome;
		Airport.Location = Loc;
		Airport.RunwayYaw = Yaw;
		Airport.IslandRadius = Radius;
		Airport.IslandHeight = Height;
		Airport.GroundColor = Color;
		Airports.Add(Airport);
	};

	AddAirport(TEXT("home"), TEXT("Meadow Field"), TEXT("Grassland"), FVector(0.f, 0.f, 0.f), 0.f, 22000.f, 500.f, FLinearColor(0.28f, 0.5f, 0.22f));
	AddAirport(TEXT("pine"), TEXT("Pine Island"), TEXT("Forest"), FVector(90000.f, 35000.f, 0.f), 25.f, 18000.f, 700.f, FLinearColor(0.16f, 0.34f, 0.16f));
	AddAirport(TEXT("mesa"), TEXT("Red Mesa"), TEXT("Desert"), FVector(40000.f, -110000.f, 0.f), -15.f, 20000.f, 900.f, FLinearColor(0.55f, 0.32f, 0.18f));
	AddAirport(TEXT("frost"), TEXT("Frost Harbor"), TEXT("Snow"), FVector(-120000.f, 80000.f, 0.f), 40.f, 17000.f, 650.f, FLinearColor(0.78f, 0.84f, 0.88f));
	AddAirport(TEXT("coral"), TEXT("Coral Atoll"), TEXT("Tropic"), FVector(150000.f, -70000.f, 0.f), 80.f, 15000.f, 350.f, FLinearColor(0.76f, 0.7f, 0.42f));

	SpawnLighting();

	AddMesh(FVector(0.f, 0.f, -40.f), FRotator::ZeroRotator, FVector(8000.f, 8000.f, 0.4f), FLinearColor(0.05f, 0.18f, 0.32f), TEXT("Cube"));

	for (const FAviAirport& Airport : Airports)
	{
		SpawnAirport(Airport);
	}

	FireLocation = FVector(52000.f, -98000.f, 920.f);
	FireMesh = AddMesh(FireLocation, FRotator::ZeroRotator, FVector(6.f, 6.f, 8.f), FLinearColor(1.f, 0.25f, 0.05f), TEXT("Cone"));
}

const FAviAirport* AAviWorldBuilder::FindAirport(FName Id) const
{
	for (const FAviAirport& Airport : Airports)
	{
		if (Airport.Id == Id)
		{
			return &Airport;
		}
	}
	return nullptr;
}

FAviGroundSample AAviWorldBuilder::SampleGround(const FVector& Location) const
{
	FAviGroundSample Sample;
	Sample.HeightCm = 0.f;
	Sample.bWater = true;
	Sample.bRunway = false;

	for (const FAviAirport& Airport : Airports)
	{
		const FVector Delta = Location - Airport.Location;
		const float Dist = FVector(Delta.X, Delta.Y, 0.f).Size();
		if (Dist <= Airport.IslandRadius)
		{
			const float Edge = FMath::Clamp(1.f - Dist / Airport.IslandRadius, 0.f, 1.f);
			Sample.HeightCm = Airport.IslandHeight * FMath::Pow(Edge, 0.35f);
			Sample.bWater = false;

			const FRotator RunwayRot(0.f, Airport.RunwayYaw, 0.f);
			const FVector Local = RunwayRot.UnrotateVector(FVector(Delta.X, Delta.Y, 0.f));
			if (FMath::Abs(Local.X) < 9000.f && FMath::Abs(Local.Y) < 1000.f)
			{
				Sample.HeightCm = Airport.IslandHeight;
				Sample.bRunway = true;
			}
			return Sample;
		}
	}
	return Sample;
}

FVector AAviWorldBuilder::GetRunwayStart(FName AirportId) const
{
	const FAviAirport* Airport = FindAirport(AirportId);
	if (!Airport)
	{
		return FVector(0.f, 0.f, 600.f);
	}
	const FRotator RunwayRot(0.f, Airport->RunwayYaw, 0.f);
	return Airport->Location + FVector(0.f, 0.f, Airport->IslandHeight + 120.f) + RunwayRot.RotateVector(FVector(-1200.f, 0.f, 0.f));
}

void AAviWorldBuilder::SetFireActive(bool bActive)
{
	bFireActive = bActive;
	if (FireMesh)
	{
		FireMesh->SetVisibility(bActive);
		FireMesh->SetCollisionEnabled(bActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	}
}
