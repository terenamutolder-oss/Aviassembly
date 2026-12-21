#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AviTypes.h"
#include "AviFlightModel.h"
#include "AviWorldBuilder.generated.h"

UCLASS()
class AVIASSEMBLY_API AAviWorldBuilder : public AActor
{
	GENERATED_BODY()

public:
	AAviWorldBuilder();

	void BuildWorld();
	const TArray<FAviAirport>& GetAirports() const { return Airports; }
	const FAviAirport* FindAirport(FName Id) const;
	FAviGroundSample SampleGround(const FVector& Location) const;
	FVector GetRunwayStart(FName AirportId) const;
	FVector GetFireLocation() const { return FireLocation; }
	void SetFireActive(bool bActive);
	bool IsFireActive() const { return bFireActive; }

private:
	UStaticMeshComponent* AddMesh(const FVector& Location, const FRotator& Rotation, const FVector& Scale, const FLinearColor& Color, const TCHAR* Shape);
	void SpawnLighting();
	void SpawnAirport(const FAviAirport& Airport);

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Meshes;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> FireMesh;

	TArray<FAviAirport> Airports;
	FVector FireLocation = FVector::ZeroVector;
	bool bFireActive = true;
};
