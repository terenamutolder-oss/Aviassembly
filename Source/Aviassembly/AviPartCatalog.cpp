#include "AviPartCatalog.h"

namespace
{
	FAviPartDef MakePart(
		const TCHAR* Id,
		const TCHAR* Name,
		EAviPartKind Kind,
		int32 Tier,
		int32 Cost,
		float Mass,
		FIntVector Size,
		FLinearColor Color,
		FVector Scale,
		const TCHAR* Shape)
	{
		FAviPartDef Def;
		Def.Id = Id;
		Def.DisplayName = Name;
		Def.Kind = Kind;
		Def.Tier = Tier;
		Def.Cost = Cost;
		Def.MassKg = Mass;
		Def.Size = Size;
		Def.Color = Color;
		Def.MeshScale = Scale;
		Def.MeshShape = Shape;
		return Def;
	}

	TArray<FAviPartDef> BuildCatalog()
	{
		TArray<FAviPartDef> Parts;

		FAviPartDef Cockpit = MakePart(TEXT("cockpit_basic"), TEXT("Basic Cockpit"), EAviPartKind::Cockpit, 0, 0, 90.f, FIntVector(1, 1, 1), FLinearColor(0.75f, 0.82f, 0.9f), FVector(1.1f, 0.9f, 0.8f), TEXT("Cube"));
		Cockpit.CargoKg = 50.f;
		Parts.Add(Cockpit);

		FAviPartDef CockpitCargo = MakePart(TEXT("cockpit_cargo"), TEXT("Cargo Cockpit"), EAviPartKind::Cockpit, 1, 450, 120.f, FIntVector(2, 1, 1), FLinearColor(0.55f, 0.62f, 0.72f), FVector(2.0f, 1.0f, 0.9f), TEXT("Cube"));
		CockpitCargo.CargoKg = 120.f;
		Parts.Add(CockpitCargo);

		Parts.Add(MakePart(TEXT("fuselage"), TEXT("Fuselage"), EAviPartKind::Fuselage, 0, 40, 35.f, FIntVector(1, 1, 1), FLinearColor(0.82f, 0.78f, 0.68f), FVector(1.0f, 0.85f, 0.75f), TEXT("Cube")));
		Parts.Add(MakePart(TEXT("fuselage_long"), TEXT("Long Fuselage"), EAviPartKind::Fuselage, 1, 110, 55.f, FIntVector(2, 1, 1), FLinearColor(0.78f, 0.74f, 0.64f), FVector(2.0f, 0.9f, 0.8f), TEXT("Cube")));

		FAviPartDef WingS = MakePart(TEXT("wing_small"), TEXT("Small Wing"), EAviPartKind::Wing, 0, 80, 22.f, FIntVector(1, 2, 1), FLinearColor(0.9f, 0.9f, 0.92f), FVector(0.9f, 2.0f, 0.12f), TEXT("Cube"));
		WingS.WingArea = 5.5f;
		Parts.Add(WingS);

		FAviPartDef WingL = MakePart(TEXT("wing_large"), TEXT("Large Wing"), EAviPartKind::Wing, 1, 220, 40.f, FIntVector(1, 3, 1), FLinearColor(0.86f, 0.88f, 0.9f), FVector(1.1f, 3.0f, 0.14f), TEXT("Cube"));
		WingL.WingArea = 11.f;
		Parts.Add(WingL);

		FAviPartDef Tail = MakePart(TEXT("tail"), TEXT("Tail Plane"), EAviPartKind::Tail, 0, 55, 14.f, FIntVector(1, 1, 1), FLinearColor(0.85f, 0.35f, 0.28f), FVector(0.7f, 1.4f, 0.1f), TEXT("Cube"));
		Tail.WingArea = 1.4f;
		Parts.Add(Tail);

		FAviPartDef Fin = MakePart(TEXT("fin"), TEXT("Tail Fin"), EAviPartKind::Tail, 0, 45, 10.f, FIntVector(1, 1, 1), FLinearColor(0.8f, 0.3f, 0.25f), FVector(0.7f, 0.1f, 1.1f), TEXT("Cube"));
		Fin.WingArea = 0.6f;
		Parts.Add(Fin);

		FAviPartDef Prop = MakePart(TEXT("engine_prop"), TEXT("Propeller Engine"), EAviPartKind::Engine, 0, 160, 70.f, FIntVector(1, 1, 1), FLinearColor(0.2f, 0.2f, 0.22f), FVector(0.8f, 0.8f, 0.8f), TEXT("Cylinder"));
		Prop.ThrustN = 9200.f;
		Prop.FuelBurn = 0.55f;
		Prop.OptimalSpeed = 32.f;
		Parts.Add(Prop);

		FAviPartDef Turbo = MakePart(TEXT("engine_turbo"), TEXT("Turboprop"), EAviPartKind::Engine, 1, 520, 95.f, FIntVector(1, 1, 1), FLinearColor(0.28f, 0.3f, 0.34f), FVector(1.0f, 0.7f, 0.7f), TEXT("Cylinder"));
		Turbo.ThrustN = 15000.f;
		Turbo.FuelBurn = 0.9f;
		Turbo.OptimalSpeed = 55.f;
		Parts.Add(Turbo);

		FAviPartDef Jet = MakePart(TEXT("engine_jet"), TEXT("Turbojet"), EAviPartKind::Engine, 2, 1400, 130.f, FIntVector(1, 1, 1), FLinearColor(0.45f, 0.48f, 0.52f), FVector(1.3f, 0.65f, 0.65f), TEXT("Cylinder"));
		Jet.ThrustN = 24000.f;
		Jet.FuelBurn = 1.8f;
		Jet.OptimalSpeed = 90.f;
		Jet.bAfterburner = true;
		Parts.Add(Jet);

		FAviPartDef FuelS = MakePart(TEXT("fuel_small"), TEXT("Fuel Tank"), EAviPartKind::Fuel, 0, 70, 18.f, FIntVector(1, 1, 1), FLinearColor(0.85f, 0.7f, 0.15f), FVector(0.8f, 0.7f, 0.55f), TEXT("Cube"));
		FuelS.FuelCapacity = 45.f;
		Parts.Add(FuelS);

		FAviPartDef FuelL = MakePart(TEXT("fuel_large"), TEXT("Long Range Tank"), EAviPartKind::Fuel, 1, 190, 30.f, FIntVector(2, 1, 1), FLinearColor(0.8f, 0.62f, 0.12f), FVector(1.6f, 0.75f, 0.6f), TEXT("Cube"));
		FuelL.FuelCapacity = 110.f;
		Parts.Add(FuelL);

		FAviPartDef Bay = MakePart(TEXT("cargo_bay"), TEXT("Cargo Bay"), EAviPartKind::Cargo, 0, 130, 28.f, FIntVector(1, 1, 1), FLinearColor(0.45f, 0.32f, 0.2f), FVector(1.0f, 1.0f, 0.7f), TEXT("Cube"));
		Bay.CargoKg = 90.f;
		Parts.Add(Bay);

		FAviPartDef Wheel = MakePart(TEXT("wheel"), TEXT("Wheel"), EAviPartKind::Gear, 0, 35, 12.f, FIntVector(1, 1, 1), FLinearColor(0.08f, 0.08f, 0.08f), FVector(0.45f, 0.22f, 0.45f), TEXT("Cylinder"));
		Wheel.WheelFriction = 0.7f;
		Parts.Add(Wheel);

		FAviPartDef WheelR = MakePart(TEXT("wheel_retract"), TEXT("Retractable Gear"), EAviPartKind::Gear, 1, 170, 16.f, FIntVector(1, 1, 1), FLinearColor(0.12f, 0.12f, 0.14f), FVector(0.4f, 0.2f, 0.4f), TEXT("Cylinder"));
		WheelR.WheelFriction = 0.85f;
		WheelR.bRetractable = true;
		Parts.Add(WheelR);

		FAviPartDef Pontoon = MakePart(TEXT("pontoon"), TEXT("Pontoon"), EAviPartKind::Pontoon, 2, 260, 26.f, FIntVector(2, 1, 1), FLinearColor(0.2f, 0.45f, 0.7f), FVector(2.0f, 0.45f, 0.35f), TEXT("Cube"));
		Parts.Add(Pontoon);

		FAviPartDef Camera = MakePart(TEXT("camera"), TEXT("Camera"), EAviPartKind::Utility, 1, 90, 4.f, FIntVector(1, 1, 1), FLinearColor(0.1f, 0.1f, 0.12f), FVector(0.25f, 0.25f, 0.25f), TEXT("Cube"));
		Parts.Add(Camera);

		return Parts;
	}
}

const TArray<FAviPartDef>& FAviPartCatalog::All()
{
	static const TArray<FAviPartDef> Parts = BuildCatalog();
	return Parts;
}

const FAviPartDef* FAviPartCatalog::Find(FName Id)
{
	for (const FAviPartDef& Def : All())
	{
		if (Def.Id == Id)
		{
			return &Def;
		}
	}
	return nullptr;
}

TArray<const FAviPartDef*> FAviPartCatalog::Unlocked(int32 Tier, bool bCreative)
{
	TArray<const FAviPartDef*> Result;
	for (const FAviPartDef& Def : All())
	{
		if (bCreative || Def.Tier <= Tier)
		{
			Result.Add(&Def);
		}
	}
	return Result;
}

FIntVector FAviPartCatalog::RotatedSize(const FAviPartDef& Def, int32 YawSteps)
{
	const int32 Steps = ((YawSteps % 4) + 4) % 4;
	if (Steps % 2 == 1)
	{
		return FIntVector(Def.Size.Y, Def.Size.X, Def.Size.Z);
	}
	return Def.Size;
}

void FAviPartCatalog::OccupiedCells(const FAviPartDef& Def, const FAviPlacedPart& Placed, TArray<FIntVector>& OutCells)
{
	const FIntVector Size = RotatedSize(Def, Placed.YawSteps);
	for (int32 X = 0; X < Size.X; ++X)
	{
		for (int32 Y = 0; Y < Size.Y; ++Y)
		{
			for (int32 Z = 0; Z < Size.Z; ++Z)
			{
				OutCells.Add(Placed.Cell + FIntVector(X, Y, Z));
			}
		}
	}
}
