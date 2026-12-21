#pragma once

#include "CoreMinimal.h"
#include "AviTypes.h"

class FAviPartCatalog
{
public:
	static const TArray<FAviPartDef>& All();
	static const FAviPartDef* Find(FName Id);
	static TArray<const FAviPartDef*> Unlocked(int32 Tier, bool bCreative);
	static FIntVector RotatedSize(const FAviPartDef& Def, int32 YawSteps);
	static void OccupiedCells(const FAviPartDef& Def, const FAviPlacedPart& Placed, TArray<FIntVector>& OutCells);
};
