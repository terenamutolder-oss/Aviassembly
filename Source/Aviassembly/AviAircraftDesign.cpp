#include "AviAircraftDesign.h"
#include "AviPartCatalog.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

void FAviAircraftDesign::Clear()
{
	Parts.Reset();
	bOccupancyDirty = true;
}

void FAviAircraftDesign::LoadStarter()
{
	Clear();
	FString Error;
	const FLinearColor Body(0.86f, 0.84f, 0.78f);
	const FLinearColor Wing(0.93f, 0.93f, 0.95f);
	Place(TEXT("cockpit_basic"), FIntVector(3, 0, 1), 0, Body, Error);
	Place(TEXT("engine_prop"), FIntVector(4, 0, 1), 0, FLinearColor(0.15f, 0.15f, 0.16f), Error);
	Place(TEXT("fuselage"), FIntVector(2, 0, 1), 0, Body, Error);
	Place(TEXT("fuselage"), FIntVector(1, 0, 1), 0, Body, Error);
	Place(TEXT("fuselage"), FIntVector(0, 0, 1), 0, Body, Error);
	Place(TEXT("wing_small"), FIntVector(1, 1, 1), 0, Wing, Error);
	Place(TEXT("wing_small"), FIntVector(1, -2, 1), 0, Wing, Error);
	Place(TEXT("tail"), FIntVector(-1, 0, 1), 0, FLinearColor(0.82f, 0.28f, 0.22f), Error);
	Place(TEXT("fin"), FIntVector(-1, 0, 2), 0, FLinearColor(0.78f, 0.24f, 0.2f), Error);
	Place(TEXT("fuel_small"), FIntVector(2, 0, 0), 0, FLinearColor(0.85f, 0.7f, 0.15f), Error);
	Place(TEXT("wheel"), FIntVector(2, 1, 0), 0, FLinearColor::Black, Error);
	Place(TEXT("wheel"), FIntVector(2, -1, 0), 0, FLinearColor::Black, Error);
	Place(TEXT("wheel"), FIntVector(0, 0, 0), 0, FLinearColor::Black, Error);
}

void FAviAircraftDesign::RebuildOccupancy() const
{
	if (!bOccupancyDirty)
	{
		return;
	}
	Occupancy.Reset();
	for (int32 Index = 0; Index < Parts.Num(); ++Index)
	{
		const FAviPartDef* Def = FAviPartCatalog::Find(Parts[Index].PartId);
		if (!Def)
		{
			continue;
		}
		TArray<FIntVector> Cells;
		FAviPartCatalog::OccupiedCells(*Def, Parts[Index], Cells);
		for (const FIntVector& Cell : Cells)
		{
			Occupancy.Add(Cell, Index);
		}
	}
	bOccupancyDirty = false;
}

bool FAviAircraftDesign::Overlaps(const FAviPartDef& Def, const FAviPlacedPart& Placed, int32 IgnoreIndex) const
{
	RebuildOccupancy();
	TArray<FIntVector> Cells;
	FAviPartCatalog::OccupiedCells(Def, Placed, Cells);
	for (const FIntVector& Cell : Cells)
	{
		if (const int32* Found = Occupancy.Find(Cell))
		{
			if (*Found != IgnoreIndex)
			{
				return true;
			}
		}
	}
	return false;
}

bool FAviAircraftDesign::TouchesExisting(const FAviPartDef& Def, const FAviPlacedPart& Placed) const
{
	if (Parts.Num() == 0)
	{
		return Def.Kind == EAviPartKind::Cockpit;
	}

	RebuildOccupancy();
	TArray<FIntVector> Cells;
	FAviPartCatalog::OccupiedCells(Def, Placed, Cells);
	static const FIntVector Neighbors[6] = {
		FIntVector(1, 0, 0), FIntVector(-1, 0, 0),
		FIntVector(0, 1, 0), FIntVector(0, -1, 0),
		FIntVector(0, 0, 1), FIntVector(0, 0, -1)
	};
	for (const FIntVector& Cell : Cells)
	{
		for (const FIntVector& Offset : Neighbors)
		{
			if (Occupancy.Contains(Cell + Offset))
			{
				return true;
			}
		}
	}
	return false;
}

bool FAviAircraftDesign::Place(FName PartId, FIntVector Cell, int32 YawSteps, FLinearColor Paint, FString& OutError)
{
	const FAviPartDef* Def = FAviPartCatalog::Find(PartId);
	if (!Def)
	{
		OutError = TEXT("Unknown part.");
		return false;
	}
	if (Parts.Num() == 0 && Def->Kind != EAviPartKind::Cockpit)
	{
		OutError = TEXT("Start with a cockpit.");
		return false;
	}
	if (Def->Kind == EAviPartKind::Cockpit)
	{
		for (const FAviPlacedPart& Existing : Parts)
		{
			const FAviPartDef* ExistingDef = FAviPartCatalog::Find(Existing.PartId);
			if (ExistingDef && ExistingDef->Kind == EAviPartKind::Cockpit)
			{
				OutError = TEXT("Only one cockpit is allowed.");
				return false;
			}
		}
	}

	FAviPlacedPart Placed;
	Placed.PartId = PartId;
	Placed.Cell = Cell;
	Placed.YawSteps = ((YawSteps % 4) + 4) % 4;
	Placed.Paint = Paint;

	if (Overlaps(*Def, Placed))
	{
		OutError = TEXT("That space is already occupied.");
		return false;
	}
	if (!TouchesExisting(*Def, Placed))
	{
		OutError = TEXT("Parts must touch the aircraft.");
		return false;
	}

	Parts.Add(Placed);
	bOccupancyDirty = true;
	OutError.Reset();
	return true;
}

bool FAviAircraftDesign::RemoveAt(FIntVector Cell)
{
	RebuildOccupancy();
	const int32* Found = Occupancy.Find(Cell);
	if (!Found)
	{
		return false;
	}
	Parts.RemoveAt(*Found);
	bOccupancyDirty = true;
	return true;
}

bool FAviAircraftDesign::GetPartAt(FIntVector Cell, FAviPlacedPart& OutPart, int32& OutIndex) const
{
	RebuildOccupancy();
	const int32* Found = Occupancy.Find(Cell);
	if (!Found)
	{
		return false;
	}
	OutIndex = *Found;
	OutPart = Parts[OutIndex];
	return true;
}

FAviAircraftStats FAviAircraftDesign::ComputeStats(float FuelAmount, float CargoKg) const
{
	FAviAircraftStats Stats;
	FVector Weighted = FVector::ZeroVector;
	float MassSum = 0.f;
	float OptimalAccum = 0.f;

	for (const FAviPlacedPart& Placed : Parts)
	{
		const FAviPartDef* Def = FAviPartCatalog::Find(Placed.PartId);
		if (!Def)
		{
			continue;
		}
		const FIntVector Size = FAviPartCatalog::RotatedSize(*Def, Placed.YawSteps);
		const FVector Center = FVector(Placed.Cell) + FVector(Size) * 0.5f;
		Weighted += Center * Def->MassKg;
		MassSum += Def->MassKg;
		Stats.DryMassKg += Def->MassKg;
		Stats.WingArea += Def->WingArea;
		Stats.MaxThrustN += Def->ThrustN;
		Stats.FuelCapacity += Def->FuelCapacity;
		Stats.FuelBurn += Def->FuelBurn;
		Stats.CargoCapacityKg += Def->CargoKg;
		Stats.WheelFriction += Def->WheelFriction;
		if (Def->Kind == EAviPartKind::Gear)
		{
			Stats.WheelCount += 1;
			Stats.bHasRetractableGear |= Def->bRetractable;
		}
		if (Def->Kind == EAviPartKind::Pontoon)
		{
			Stats.PontoonCount += 1;
		}
		if (Def->Kind == EAviPartKind::Engine)
		{
			Stats.EngineCount += 1;
			OptimalAccum += Def->OptimalSpeed;
			Stats.bHasAfterburner |= Def->bAfterburner;
		}
		if (Def->Kind == EAviPartKind::Cockpit)
		{
			Stats.CockpitCount += 1;
		}
		if (Def->Kind == EAviPartKind::Tail || Def->Kind == EAviPartKind::Wing)
		{
			Stats.ControlPower += FMath::Max(0.4f, Def->WingArea);
		}
		if (Def->Id == TEXT("camera"))
		{
			Stats.bHasCamera = true;
		}
	}

	Stats.CenterOfMassCells = MassSum > KINDA_SMALL_NUMBER ? Weighted / MassSum : FVector::ZeroVector;
	Stats.FuelMassKg = FMath::Clamp(FuelAmount, 0.f, Stats.FuelCapacity) * 0.72f;
	Stats.CargoMassKg = FMath::Max(0.f, CargoKg);
	Stats.TotalMassKg = Stats.DryMassKg + Stats.FuelMassKg + Stats.CargoMassKg;
	Stats.OptimalSpeed = Stats.EngineCount > 0 ? OptimalAccum / Stats.EngineCount : 30.f;
	if (Stats.WheelCount > 0)
	{
		Stats.WheelFriction /= Stats.WheelCount;
	}

	const float WeightN = Stats.TotalMassKg * 9.81f;
	const float ClMax = 1.35f;
	const float Rho = 1.225f;
	if (Stats.WingArea > 0.1f)
	{
		Stats.StallSpeedMs = FMath::Sqrt((2.f * WeightN) / (Rho * Stats.WingArea * ClMax));
	}
	else
	{
		Stats.StallSpeedMs = 999.f;
	}

	const float Cruise = FMath::Max(Stats.OptimalSpeed, Stats.StallSpeedMs + 8.f);
	const float Burn = FMath::Max(Stats.FuelBurn, 0.05f);
	const float Hours = Stats.FuelCapacity / (Burn * 3600.f / 1.f) * 1.f;
	// FuelBurn is liters per second at full throttle. Cruise uses about 70% throttle.
	const float CruiseBurn = Burn * 0.7f;
	const float EnduranceSec = CruiseBurn > KINDA_SMALL_NUMBER ? Stats.FuelCapacity / CruiseBurn : 0.f;
	Stats.EstimatedRangeKm = (Cruise * EnduranceSec) / 1000.f;
	(void)Hours;
	return Stats;
}

bool FAviAircraftDesign::ValidateForFlight(FString& OutError) const
{
	const FAviAircraftStats Stats = ComputeStats(0.f, 0.f);
	if (Stats.CockpitCount < 1)
	{
		OutError = TEXT("The plane needs a cockpit.");
		return false;
	}
	if (Stats.WingArea < 4.f)
	{
		OutError = TEXT("Add wings so the plane can lift off.");
		return false;
	}
	if (Stats.EngineCount < 1)
	{
		OutError = TEXT("Add at least one engine.");
		return false;
	}
	if (Stats.WheelCount < 2 && Stats.PontoonCount < 2)
	{
		OutError = TEXT("Add wheels or a pair of pontoons.");
		return false;
	}
	if (Stats.FuelCapacity <= 0.f)
	{
		OutError = TEXT("Add a fuel tank.");
		return false;
	}
	if (Stats.ControlPower < 1.5f)
	{
		OutError = TEXT("Add a tail so the plane can be controlled.");
		return false;
	}
	OutError.Reset();
	return true;
}

int32 FAviAircraftDesign::GetPartCost() const
{
	int32 Cost = 0;
	for (const FAviPlacedPart& Placed : Parts)
	{
		if (const FAviPartDef* Def = FAviPartCatalog::Find(Placed.PartId))
		{
			Cost += Def->Cost;
		}
	}
	return Cost;
}

FString FAviAircraftDesign::ToJson() const
{
	TArray<TSharedPtr<FJsonValue>> Array;
	for (const FAviPlacedPart& Placed : Parts)
	{
		TSharedPtr<FJsonObject> Obj = MakeShared<FJsonObject>();
		Obj->SetStringField(TEXT("id"), Placed.PartId.ToString());
		Obj->SetNumberField(TEXT("x"), Placed.Cell.X);
		Obj->SetNumberField(TEXT("y"), Placed.Cell.Y);
		Obj->SetNumberField(TEXT("z"), Placed.Cell.Z);
		Obj->SetNumberField(TEXT("yaw"), Placed.YawSteps);
		Obj->SetNumberField(TEXT("r"), Placed.Paint.R);
		Obj->SetNumberField(TEXT("g"), Placed.Paint.G);
		Obj->SetNumberField(TEXT("b"), Placed.Paint.B);
		Array.Add(MakeShared<FJsonValueObject>(Obj));
	}
	TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();
	Root->SetArrayField(TEXT("parts"), Array);
	FString Out;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Out);
	FJsonSerializer::Serialize(Root.ToSharedRef(), Writer);
	return Out;
}

bool FAviAircraftDesign::FromJson(const FString& Json)
{
	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Json);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		return false;
	}
	const TArray<TSharedPtr<FJsonValue>>* Array = nullptr;
	if (!Root->TryGetArrayField(TEXT("parts"), Array))
	{
		return false;
	}

	Clear();
	for (const TSharedPtr<FJsonValue>& Value : *Array)
	{
		const TSharedPtr<FJsonObject> Obj = Value->AsObject();
		if (!Obj.IsValid())
		{
			continue;
		}
		FString Error;
		const FName Id(*Obj->GetStringField(TEXT("id")));
		const FIntVector Cell(
			static_cast<int32>(Obj->GetNumberField(TEXT("x"))),
			static_cast<int32>(Obj->GetNumberField(TEXT("y"))),
			static_cast<int32>(Obj->GetNumberField(TEXT("z"))));
		const int32 Yaw = static_cast<int32>(Obj->GetNumberField(TEXT("yaw")));
		const FLinearColor Paint(
			Obj->GetNumberField(TEXT("r")),
			Obj->GetNumberField(TEXT("g")),
			Obj->GetNumberField(TEXT("b")));
		Place(Id, Cell, Yaw, Paint, Error);
	}
	return Parts.Num() > 0;
}
