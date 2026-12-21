#pragma once

#include "CoreMinimal.h"
#include "AviTypes.h"

struct FAviGroundSample
{
	float HeightCm = 0.f;
	bool bWater = false;
	bool bRunway = false;
};

class FAviFlightModel
{
public:
	static void ResetOnRunway(FAviFlightState& State, const FAviAircraftStats& Stats, const FVector& RunwayStart, float RunwayYaw);
	static void Step(
		FAviFlightState& State,
		const FAviAircraftStats& Stats,
		const FAviFlightInput& Input,
		const FAviGroundSample& Ground,
		float DeltaSeconds);
};
