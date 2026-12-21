#pragma once

#include "CoreMinimal.h"
#include "AviAircraftDesign.h"

class AActor;
class USceneComponent;
class UStaticMeshComponent;

class FAviVisuals
{
public:
	static UStaticMeshComponent* SpawnPartMesh(AActor* Owner, USceneComponent* AttachParent, const FAviPlacedPart& Placed, const FVector& LocalOrigin, bool bGhost);
	static void ClearMeshes(TArray<TObjectPtr<UStaticMeshComponent>>& Meshes);
};
