#include "AviGameInstance.h"
#include "AviPartCatalog.h"
#include "Dom/JsonObject.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

namespace
{
	FString SavePath()
	{
		return FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("AviSave.json"));
	}
}

void UAviGameInstance::Init()
{
	Super::Init();
	Design.LoadStarter();
	RefreshMissions();
}

void UAviGameInstance::StartNewGame(EAviPlayMode Mode)
{
	PlayMode = Mode;
	Money = Mode == EAviPlayMode::Hard ? 500 : 800;
	ResearchTier = Mode == EAviPlayMode::Creative ? 3 : 0;
	MissionsCompleted = 0;
	bAutoSteer = true;
	Design.LoadStarter();
	StatusMessage.Reset();
	RefreshMissions();
	SaveGame();
}

bool UAviGameInstance::CanUsePart(const FAviPartDef& Def) const
{
	return IsCreative() || Def.Tier <= ResearchTier;
}

int32 UAviGameInstance::ResearchCostForNextTier() const
{
	if (ResearchTier >= 3)
	{
		return 0;
	}
	static const int32 Costs[3] = { 600, 1400, 2600 };
	return Costs[ResearchTier];
}

bool UAviGameInstance::TryResearch()
{
	if (IsCreative() || ResearchTier >= 3)
	{
		return false;
	}
	const int32 Cost = ResearchCostForNextTier();
	if (Money < Cost)
	{
		StatusMessage = TEXT("Not enough coins to research the next parts.");
		return false;
	}
	Money -= Cost;
	ResearchTier += 1;
	StatusMessage = FString::Printf(TEXT("Research complete. Tier %d parts unlocked."), ResearchTier);
	RefreshMissions();
	SaveGame();
	return true;
}

void UAviGameInstance::RefreshMissions()
{
	Missions.Reset();

	auto Add = [this](const TCHAR* Id, const TCHAR* Title, const TCHAR* From, const TCHAR* To, EAviCargoKind Cargo, float Kg, int32 Reward, float TimeLimit, bool bFire, int32 MinTier)
	{
		if (!IsCreative() && ResearchTier < MinTier && MissionsCompleted < MinTier * 2)
		{
			return;
		}
		FAviMission Mission;
		Mission.Id = Id;
		Mission.Title = Title;
		Mission.FromAirport = From;
		Mission.ToAirport = To;
		Mission.Cargo = Cargo;
		Mission.CargoKg = Kg;
		Mission.Reward = IsHard() ? FMath::RoundToInt(Reward * 0.7f) : Reward;
		Mission.TimeLimitSec = TimeLimit;
		Mission.bFirefight = bFire;
		Missions.Add(Mission);
	};

	Add(TEXT("m_local"), TEXT("Mail to Pine Island"), TEXT("home"), TEXT("pine"), EAviCargoKind::Standard, 40.f, 220, 0.f, false, 0);
	Add(TEXT("m_fragile"), TEXT("Glassware to Pine Island"), TEXT("home"), TEXT("pine"), EAviCargoKind::Fragile, 35.f, 280, 0.f, false, 0);
	Add(TEXT("m_mesa"), TEXT("Tools for Red Mesa"), TEXT("home"), TEXT("mesa"), EAviCargoKind::Heavy, 110.f, 420, 0.f, false, 1);
	Add(TEXT("m_frost"), TEXT("Medicine to Frost Harbor"), TEXT("pine"), TEXT("frost"), EAviCargoKind::Perishable, 50.f, 560, 240.f, false, 1);
	Add(TEXT("m_coral"), TEXT("Supplies to Coral Atoll"), TEXT("mesa"), TEXT("coral"), EAviCargoKind::Standard, 70.f, 640, 0.f, false, 2);
	Add(TEXT("m_fire"), TEXT("Fire near Red Mesa"), TEXT("home"), TEXT("mesa"), EAviCargoKind::Water, 0.f, 500, 0.f, true, 2);
	Add(TEXT("m_return"), TEXT("Return cargo to Meadow Field"), TEXT("coral"), TEXT("home"), EAviCargoKind::Heavy, 130.f, 780, 0.f, false, 2);
}

FAviMission* UAviGameInstance::FindMission(const FString& Id)
{
	for (FAviMission& Mission : Missions)
	{
		if (Mission.Id == Id)
		{
			return &Mission;
		}
	}
	return nullptr;
}

void UAviGameInstance::SaveGame() const
{
	TSharedPtr<FJsonObject> Root = MakeShared<FJsonObject>();
	Root->SetNumberField(TEXT("mode"), static_cast<int32>(PlayMode));
	Root->SetNumberField(TEXT("money"), Money);
	Root->SetNumberField(TEXT("tier"), ResearchTier);
	Root->SetNumberField(TEXT("completed"), MissionsCompleted);
	Root->SetBoolField(TEXT("autoSteer"), bAutoSteer);
	Root->SetStringField(TEXT("design"), Design.ToJson());

	FString Out;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Out);
	FJsonSerializer::Serialize(Root.ToSharedRef(), Writer);
	FFileHelper::SaveStringToFile(Out, *SavePath());
}

bool UAviGameInstance::LoadGame()
{
	FString In;
	if (!FFileHelper::LoadFileToString(In, *SavePath()))
	{
		return false;
	}
	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(In);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		return false;
	}
	PlayMode = static_cast<EAviPlayMode>(static_cast<int32>(Root->GetNumberField(TEXT("mode"))));
	Money = static_cast<int32>(Root->GetNumberField(TEXT("money")));
	ResearchTier = static_cast<int32>(Root->GetNumberField(TEXT("tier")));
	MissionsCompleted = static_cast<int32>(Root->GetNumberField(TEXT("completed")));
	bAutoSteer = Root->GetBoolField(TEXT("autoSteer"));
	const FString DesignJson = Root->GetStringField(TEXT("design"));
	if (!Design.FromJson(DesignJson))
	{
		Design.LoadStarter();
	}
	RefreshMissions();
	return true;
}
