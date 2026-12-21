#pragma once

#include "CoreMinimal.h"
#include "AviTypes.h"

class FAviAircraftDesign
{
public:
	void Clear();
	void LoadStarter();
	bool Place(FName PartId, FIntVector Cell, int32 YawSteps, FLinearColor Paint, FString& OutError);
	bool RemoveAt(FIntVector Cell);
	bool GetPartAt(FIntVector Cell, FAviPlacedPart& OutPart, int32& OutIndex) const;
	FAviAircraftStats ComputeStats(float FuelAmount, float CargoKg) const;
	bool ValidateForFlight(FString& OutError) const;
	FString ToJson() const;
	bool FromJson(const FString& Json);

	const TArray<FAviPlacedPart>& GetParts() const { return Parts; }
	int32 GetPartCost() const;

private:
	bool Overlaps(const FAviPartDef& Def, const FAviPlacedPart& Placed, int32 IgnoreIndex = INDEX_NONE) const;
	bool TouchesExisting(const FAviPartDef& Def, const FAviPlacedPart& Placed) const;
	void RebuildOccupancy() const;

	TArray<FAviPlacedPart> Parts;
	mutable TMap<FIntVector, int32> Occupancy;
	mutable bool bOccupancyDirty = true;
};
