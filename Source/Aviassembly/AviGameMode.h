#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AviTypes.h"
#include "AviAircraftDesign.h"
#include "AviGameMode.generated.h"

class AAviWorldBuilder;
class AAviAircraft;
class AAviHangarPawn;
class UStaticMeshComponent;

UCLASS()
class AVIASSEMBLY_API AAviGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAviGameMode();

	virtual void StartPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void BeginMode(EAviPlayMode Mode, bool bContinue);
	void EnterHangar();
	void EnterFlight(bool bMissionFlight);
	void ReturnToHangar();
	void HandleHudClick(const FString& ButtonId);
	void PlaceUnderCursor();
	void RemoveUnderCursor();
	void RotatePlacement();
	void ToggleMirror();
	void UndoBuild();
	void CyclePaint();
	void ResetFlight();
	void TogglePause();
	void ScoopOrDrop(bool bDrop);

	EAviGamePhase Phase = EAviGamePhase::MainMenu;
	FName SelectedPartId = TEXT("fuselage");
	int32 PlacementYaw = 0;
	bool bMirror = true;
	float LoadedCargoKg = 0.f;
	FString ActiveMissionId;
	FString FlightHint;
	FString ResultTitle;
	FString ResultBody;

	UPROPERTY()
	TObjectPtr<AAviAircraft> Aircraft;

	UPROPERTY()
	TObjectPtr<AAviWorldBuilder> WorldBuilder;

	UPROPERTY()
	TObjectPtr<AAviHangarPawn> HangarPawn;

private:
	void EnsureWorld();
	void RebuildHangarPreview();
	void SpawnHangarPawn();
	bool CursorToCell(FIntVector& OutCell) const;
	void PushUndo();
	void UpdateMissionProgress(float DeltaSeconds);
	void FinishMission(bool bSuccess, const FString& Reason);
	FLinearColor CurrentPaint() const;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> PreviewMeshes;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> GhostMesh;

	TArray<FString> UndoStack;
	int32 PaintIndex = 0;
	bool bMissionFlight = false;
	FName DepartureAirport = TEXT("home");
	FVector HangarOrigin = FVector(0.f, 900.f, 620.f);
};
