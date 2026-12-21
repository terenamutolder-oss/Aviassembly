#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AviTypes.h"
#include "AviAircraftDesign.h"
#include "AviGameInstance.generated.h"

UCLASS()
class AVIASSEMBLY_API UAviGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;

	void StartNewGame(EAviPlayMode Mode);
	void SaveGame() const;
	bool LoadGame();

	EAviPlayMode PlayMode = EAviPlayMode::Campaign;
	int32 Money = 800;
	int32 ResearchTier = 0;
	int32 MissionsCompleted = 0;
	bool bAutoSteer = true;
	FAviAircraftDesign Design;
	TArray<FAviMission> Missions;
	FString StatusMessage;

	bool IsCreative() const { return PlayMode == EAviPlayMode::Creative; }
	bool IsHard() const { return PlayMode == EAviPlayMode::Hard; }
	bool CanUsePart(const FAviPartDef& Def) const;
	int32 ResearchCostForNextTier() const;
	bool TryResearch();
	void RefreshMissions();
	FAviMission* FindMission(const FString& Id);
};
