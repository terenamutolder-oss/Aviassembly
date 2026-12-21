#include "AviGameMode.h"
#include "AviAircraft.h"
#include "AviGameInstance.h"
#include "AviHangarPawn.h"
#include "AviHUD.h"
#include "AviPartCatalog.h"
#include "AviPlayerController.h"
#include "AviVisuals.h"
#include "AviWorldBuilder.h"
#include "Kismet/GameplayStatics.h"

AAviGameMode::AAviGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	DefaultPawnClass = AAviHangarPawn::StaticClass();
	PlayerControllerClass = AAviPlayerController::StaticClass();
	HUDClass = AAviHUD::StaticClass();
}

void AAviGameMode::StartPlay()
{
	Super::StartPlay();
	EnsureWorld();
	HangarPawn = Cast<AAviHangarPawn>(UGameplayStatics::GetPlayerPawn(this, 0));
	SpawnHangarPawn();
	Phase = EAviGamePhase::MainMenu;
	if (UAviGameInstance* GI = GetGameInstance<UAviGameInstance>())
	{
		GI->StatusMessage = TEXT("Choose a mode to begin.");
	}
}

void AAviGameMode::EnsureWorld()
{
	if (WorldBuilder)
	{
		return;
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	WorldBuilder = GetWorld()->SpawnActor<AAviWorldBuilder>(FVector::ZeroVector, FRotator::ZeroRotator, Params);
	if (WorldBuilder)
	{
		WorldBuilder->BuildWorld();
		if (const FAviAirport* Home = WorldBuilder->FindAirport(TEXT("home")))
		{
			HangarOrigin = Home->Location + FVector(0.f, 900.f, Home->IslandHeight + 140.f);
		}
	}
}

void AAviGameMode::SpawnHangarPawn()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC)
	{
		return;
	}
	if (!HangarPawn)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		HangarPawn = GetWorld()->SpawnActor<AAviHangarPawn>(HangarOrigin + FVector(-600.f, -900.f, 500.f), FRotator(-18.f, 40.f, 0.f), Params);
	}
	if (HangarPawn)
	{
		HangarPawn->SetActorLocation(HangarOrigin + FVector(-700.f, -1100.f, 480.f));
		HangarPawn->SetActorRotation(FRotator(-16.f, 48.f, 0.f));
		PC->Possess(HangarPawn);
	}
}

void AAviGameMode::BeginMode(EAviPlayMode Mode, bool bContinue)
{
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI)
	{
		return;
	}
	if (bContinue)
	{
		if (!GI->LoadGame())
		{
			GI->StartNewGame(EAviPlayMode::Campaign);
			GI->StatusMessage = TEXT("No save found. Started a new campaign.");
		}
		else
		{
			GI->StatusMessage = TEXT("Save loaded.");
		}
	}
	else
	{
		GI->StartNewGame(Mode);
	}
	EnterHangar();
}

void AAviGameMode::EnterHangar()
{
	if (Aircraft)
	{
		Aircraft->Destroy();
		Aircraft = nullptr;
	}
	Phase = EAviGamePhase::Hangar;
	bMissionFlight = false;
	SpawnHangarPawn();
	RebuildHangarPreview();
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		PC->bShowMouseCursor = true;
		PC->SetInputMode(FInputModeGameAndUI());
	}
}

void AAviGameMode::RebuildHangarPreview()
{
	FAviVisuals::ClearMeshes(PreviewMeshes);
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI || !HangarPawn)
	{
		return;
	}

	AActor* Anchor = HangarPawn;
	const FAviAircraftStats Stats = GI->Design.ComputeStats(0.f, 0.f);
	for (const FAviPlacedPart& Part : GI->Design.GetParts())
	{
		if (UStaticMeshComponent* Mesh = FAviVisuals::SpawnPartMesh(Anchor, Anchor->GetRootComponent(), Part, FVector::ZeroVector, false))
		{
			Mesh->SetUsingAbsoluteLocation(true);
			Mesh->SetUsingAbsoluteRotation(true);
			const FAviPartDef* Def = FAviPartCatalog::Find(Part.PartId);
			const FIntVector Size = Def ? FAviPartCatalog::RotatedSize(*Def, Part.YawSteps) : FIntVector(1, 1, 1);
			const FVector Center = HangarOrigin + (FVector(Part.Cell) + FVector(Size) * 0.5f) * AviGrid::CellSize;
			Mesh->SetWorldLocation(Center);
			Mesh->SetWorldRotation(FRotator(0.f, Part.YawSteps * 90.f, 0.f));
			PreviewMeshes.Add(Mesh);
		}
	}
	(void)Stats;
}

bool AAviGameMode::CursorToCell(FIntVector& OutCell) const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC)
	{
		return false;
	}
	FVector WorldOrigin;
	FVector WorldDirection;
	if (!PC->DeprojectMousePositionToWorld(WorldOrigin, WorldDirection))
	{
		return false;
	}
	const float PlaneZ = HangarOrigin.Z;
	if (FMath::Abs(WorldDirection.Z) < KINDA_SMALL_NUMBER)
	{
		return false;
	}
	const float T = (PlaneZ - WorldOrigin.Z) / WorldDirection.Z;
	if (T < 0.f)
	{
		return false;
	}
	const FVector Hit = WorldOrigin + WorldDirection * T;
	const FVector Local = (Hit - HangarOrigin) / AviGrid::CellSize;
	int32 Height = 1;
	if (const FAviPartDef* Def = FAviPartCatalog::Find(SelectedPartId))
	{
		if (Def->Kind == EAviPartKind::Gear || Def->Kind == EAviPartKind::Fuel || Def->Kind == EAviPartKind::Pontoon)
		{
			Height = 0;
		}
		else if (Def->Id == TEXT("fin"))
		{
			Height = 2;
		}
	}
	OutCell = FIntVector(FMath::FloorToInt(Local.X), FMath::FloorToInt(Local.Y), Height);
	return true;
}

void AAviGameMode::PushUndo()
{
	if (UAviGameInstance* GI = GetGameInstance<UAviGameInstance>())
	{
		UndoStack.Add(GI->Design.ToJson());
		if (UndoStack.Num() > 24)
		{
			UndoStack.RemoveAt(0);
		}
	}
}

FLinearColor AAviGameMode::CurrentPaint() const
{
	static const FLinearColor Palette[] = {
		FLinearColor(0.86f, 0.84f, 0.78f),
		FLinearColor(0.85f, 0.2f, 0.18f),
		FLinearColor(0.15f, 0.35f, 0.75f),
		FLinearColor(0.15f, 0.55f, 0.28f),
		FLinearColor(0.9f, 0.75f, 0.15f),
		FLinearColor(0.12f, 0.12f, 0.14f)
	};
	return Palette[PaintIndex % 6];
}

void AAviGameMode::PlaceUnderCursor()
{
	if (Phase != EAviGamePhase::Hangar)
	{
		return;
	}
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	const FAviPartDef* Def = FAviPartCatalog::Find(SelectedPartId);
	if (!GI || !Def)
	{
		return;
	}
	if (!GI->CanUsePart(*Def))
	{
		GI->StatusMessage = TEXT("Research that part first.");
		return;
	}

	FIntVector Cell;
	if (!CursorToCell(Cell))
	{
		return;
	}

	const bool bCharge = !GI->IsCreative();
	if (bCharge && GI->Money < Def->Cost)
	{
		GI->StatusMessage = TEXT("Not enough coins for that part.");
		return;
	}

	PushUndo();
	FString Error;
	if (!GI->Design.Place(SelectedPartId, Cell, PlacementYaw, CurrentPaint(), Error))
	{
		UndoStack.Pop();
		GI->StatusMessage = Error;
		return;
	}
	if (bCharge)
	{
		GI->Money -= Def->Cost;
	}

	if (bMirror && Cell.Y != 0)
	{
		const FIntVector Size = FAviPartCatalog::RotatedSize(*Def, PlacementYaw);
		const FIntVector MirrorCell(Cell.X, -Cell.Y - Size.Y + 1, Cell.Z);
		if (!bCharge || GI->Money >= Def->Cost)
		{
			FString MirrorError;
			if (GI->Design.Place(SelectedPartId, MirrorCell, PlacementYaw, CurrentPaint(), MirrorError) && bCharge)
			{
				GI->Money -= Def->Cost;
			}
		}
	}

	GI->StatusMessage = FString::Printf(TEXT("Placed %s."), *Def->DisplayName);
	RebuildHangarPreview();
}

void AAviGameMode::RemoveUnderCursor()
{
	if (Phase != EAviGamePhase::Hangar)
	{
		return;
	}
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	FIntVector Cell;
	if (!GI || !CursorToCell(Cell))
	{
		return;
	}
	FAviPlacedPart Existing;
	int32 Index = INDEX_NONE;
	const bool bFound = GI->Design.GetPartAt(Cell, Existing, Index)
		|| GI->Design.GetPartAt(FIntVector(Cell.X, Cell.Y, 0), Existing, Index)
		|| GI->Design.GetPartAt(FIntVector(Cell.X, Cell.Y, 2), Existing, Index);
	if (!bFound)
	{
		return;
	}
	PushUndo();
	GI->Design.RemoveAt(Existing.Cell);
	if (!GI->IsCreative())
	{
		if (const FAviPartDef* Removed = FAviPartCatalog::Find(Existing.PartId))
		{
			GI->Money += Removed->Cost;
		}
	}
	GI->StatusMessage = TEXT("Part removed.");
	RebuildHangarPreview();
}

void AAviGameMode::RotatePlacement()
{
	if (Phase == EAviGamePhase::Hangar)
	{
		PlacementYaw = (PlacementYaw + 1) % 4;
	}
}

void AAviGameMode::ToggleMirror()
{
	if (Phase == EAviGamePhase::Hangar)
	{
		bMirror = !bMirror;
	}
}

void AAviGameMode::UndoBuild()
{
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI || UndoStack.Num() == 0 || Phase != EAviGamePhase::Hangar)
	{
		return;
	}
	GI->Design.FromJson(UndoStack.Pop());
	RebuildHangarPreview();
}

void AAviGameMode::CyclePaint()
{
	PaintIndex = (PaintIndex + 1) % 6;
}

void AAviGameMode::EnterFlight(bool bStartMission)
{
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI || !WorldBuilder)
	{
		return;
	}
	FString Error;
	if (!GI->Design.ValidateForFlight(Error))
	{
		GI->StatusMessage = Error;
		return;
	}

	LoadedCargoKg = 0.f;
	DepartureAirport = TEXT("home");
	bMissionFlight = bStartMission;
	ActiveMissionId.Reset();
	FlightHint = TEXT("Free flight. Land back at an airport.");

	if (bStartMission)
	{
		for (FAviMission& Mission : GI->Missions)
		{
			if (Mission.bAccepted && !Mission.bCompleted)
			{
				const FAviAircraftStats Stats = GI->Design.ComputeStats(GI->Design.ComputeStats(0.f, 0.f).FuelCapacity, Mission.CargoKg);
				if (!Mission.bFirefight && Mission.CargoKg > Stats.CargoCapacityKg)
				{
					GI->StatusMessage = TEXT("This plane cannot carry that cargo.");
					return;
				}
				ActiveMissionId = Mission.Id;
				LoadedCargoKg = Mission.bFirefight ? 0.f : Mission.CargoKg;
				DepartureAirport = Mission.FromAirport;
				Mission.ElapsedSec = 0.f;
				FlightHint = Mission.bFirefight
					? TEXT("Scoop water with F over the sea, then press V over the fire.")
					: FString::Printf(TEXT("Deliver cargo to %s."), *Mission.ToAirport.ToString());
				break;
			}
		}
	}

	FAviVisuals::ClearMeshes(PreviewMeshes);

	const FAviAirport* Airport = WorldBuilder->FindAirport(DepartureAirport);
	const FVector Start = WorldBuilder->GetRunwayStart(DepartureAirport);
	const float Yaw = Airport ? Airport->RunwayYaw : 0.f;

	if (Aircraft)
	{
		Aircraft->Destroy();
	}
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Aircraft = GetWorld()->SpawnActor<AAviAircraft>(Start, FRotator(0.f, Yaw, 0.f), Params);
	if (Aircraft)
	{
		Aircraft->Assemble(GI->Design, LoadedCargoKg, WorldBuilder, Start, Yaw);
	}

	Phase = EAviGamePhase::Flight;
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		PC->bShowMouseCursor = false;
		PC->SetInputMode(FInputModeGameOnly());
		if (Aircraft)
		{
			PC->Possess(Aircraft);
		}
	}
}

void AAviGameMode::ReturnToHangar()
{
	EnterHangar();
	if (UAviGameInstance* GI = GetGameInstance<UAviGameInstance>())
	{
		GI->SaveGame();
	}
}

void AAviGameMode::ResetFlight()
{
	if (Phase != EAviGamePhase::Flight || !Aircraft || !WorldBuilder)
	{
		return;
	}
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI)
	{
		return;
	}
	const FAviAirport* Airport = WorldBuilder->FindAirport(DepartureAirport);
	Aircraft->Assemble(GI->Design, LoadedCargoKg, WorldBuilder, WorldBuilder->GetRunwayStart(DepartureAirport), Airport ? Airport->RunwayYaw : 0.f);
}

void AAviGameMode::TogglePause()
{
	if (Phase == EAviGamePhase::Flight)
	{
		Phase = EAviGamePhase::Paused;
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			PC->bShowMouseCursor = true;
			PC->SetInputMode(FInputModeGameAndUI());
		}
	}
	else if (Phase == EAviGamePhase::Paused)
	{
		Phase = EAviGamePhase::Flight;
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
		{
			PC->bShowMouseCursor = false;
			PC->SetInputMode(FInputModeGameOnly());
		}
	}
}

void AAviGameMode::ScoopOrDrop(bool bDrop)
{
	if (Phase != EAviGamePhase::Flight || !Aircraft || !WorldBuilder)
	{
		return;
	}
	FAviFlightState& State = Aircraft->MutableState();
	if (!bDrop)
	{
		const FAviGroundSample Ground = WorldBuilder->SampleGround(State.Position);
		if (Ground.bWater && State.AltitudeM < 18.f && State.AirspeedMs < 45.f)
		{
			State.Water = FMath::Min(80.f, State.Water + 25.f);
			FlightHint = TEXT("Water loaded. Fly to the fire and press V.");
		}
	}
	else if (State.Water > 0.f)
	{
		const float Dist = FVector::Dist(State.Position, WorldBuilder->GetFireLocation());
		if (WorldBuilder->IsFireActive() && Dist < 2500.f && State.AltitudeM < 80.f)
		{
			WorldBuilder->SetFireActive(false);
			State.Water = 0.f;
			FinishMission(true, TEXT("Fire extinguished."));
		}
		else
		{
			State.Water = 0.f;
			FlightHint = TEXT("Water dropped away from the fire.");
		}
	}
}

void AAviGameMode::FinishMission(bool bSuccess, const FString& Reason)
{
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI)
	{
		return;
	}
	FAviMission* Mission = GI->FindMission(ActiveMissionId);
	if (bSuccess && Mission)
	{
		Mission->bCompleted = true;
		Mission->bAccepted = false;
		GI->Money += Mission->Reward;
		GI->MissionsCompleted += 1;
		ResultTitle = TEXT("Mission complete");
		ResultBody = FString::Printf(TEXT("%s  +%d coins"), *Reason, Mission->Reward);
	}
	else
	{
		if (Mission)
		{
			Mission->bFailed = true;
			Mission->bAccepted = false;
		}
		ResultTitle = TEXT("Mission failed");
		ResultBody = Reason;
	}
	GI->SaveGame();
	Phase = EAviGamePhase::Result;
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		PC->bShowMouseCursor = true;
		PC->SetInputMode(FInputModeGameAndUI());
	}
}

void AAviGameMode::UpdateMissionProgress(float DeltaSeconds)
{
	if (!bMissionFlight || Phase != EAviGamePhase::Flight || !Aircraft || !WorldBuilder)
	{
		return;
	}
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	FAviMission* Mission = GI ? GI->FindMission(ActiveMissionId) : nullptr;
	if (!Mission)
	{
		return;
	}
	Mission->ElapsedSec += DeltaSeconds;
	if (Aircraft->IsCrashed())
	{
		FinishMission(false, TEXT("The aircraft crashed."));
		return;
	}
	if (Mission->TimeLimitSec > 0.f && Mission->ElapsedSec > Mission->TimeLimitSec)
	{
		FinishMission(false, TEXT("The cargo spoiled before delivery."));
		return;
	}
	if (Mission->bFirefight)
	{
		return;
	}

	const FAviAirport* Dest = WorldBuilder->FindAirport(Mission->ToAirport);
	if (!Dest)
	{
		return;
	}
	const FAviFlightState& State = Aircraft->GetState();
	const float Dist = FVector::Dist2D(State.Position, Dest->Location);
	if (Dist < Dest->IslandRadius && State.bOnGround && State.AirspeedMs < 8.f)
	{
		if (Mission->Cargo == EAviCargoKind::Fragile && State.LastImpactMs > 4.2f)
		{
			FinishMission(false, TEXT("The fragile cargo broke on a hard landing."));
			return;
		}
		FinishMission(true, TEXT("Cargo delivered."));
	}
}

void AAviGameMode::HandleHudClick(const FString& ButtonId)
{
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!GI || ButtonId.IsEmpty())
	{
		return;
	}

	if (ButtonId == TEXT("campaign")) { BeginMode(EAviPlayMode::Campaign, false); return; }
	if (ButtonId == TEXT("creative")) { BeginMode(EAviPlayMode::Creative, false); return; }
	if (ButtonId == TEXT("hard")) { BeginMode(EAviPlayMode::Hard, false); return; }
	if (ButtonId == TEXT("continue")) { BeginMode(EAviPlayMode::Campaign, true); return; }
	if (ButtonId == TEXT("fly"))
	{
		bool bMission = false;
		for (const FAviMission& Mission : GI->Missions)
		{
			bMission |= Mission.bAccepted && !Mission.bCompleted;
		}
		EnterFlight(bMission);
		return;
	}
	if (ButtonId == TEXT("save")) { GI->SaveGame(); GI->StatusMessage = TEXT("Design saved."); return; }
	if (ButtonId == TEXT("research")) { GI->TryResearch(); return; }
	if (ButtonId == TEXT("starter")) { PushUndo(); GI->Design.LoadStarter(); RebuildHangarPreview(); GI->StatusMessage = TEXT("Starter plane restored."); return; }
	if (ButtonId == TEXT("resume")) { TogglePause(); return; }
	if (ButtonId == TEXT("hangar")) { ReturnToHangar(); return; }
	if (ButtonId == TEXT("menu"))
	{
		if (Aircraft) { Aircraft->Destroy(); Aircraft = nullptr; }
		Phase = EAviGamePhase::MainMenu;
		SpawnHangarPawn();
		return;
	}
	if (ButtonId.StartsWith(TEXT("part:")))
	{
		SelectedPartId = FName(*ButtonId.RightChop(5));
		return;
	}
	if (ButtonId.StartsWith(TEXT("mission:")))
	{
		const FString Id = ButtonId.RightChop(8);
		for (FAviMission& Mission : GI->Missions)
		{
			Mission.bAccepted = Mission.Id == Id;
		}
		if (FAviMission* Mission = GI->FindMission(Id))
		{
			GI->StatusMessage = FString::Printf(TEXT("Accepted: %s"), *Mission->Title);
		}
	}
}

void AAviGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Phase == EAviGamePhase::Hangar && PreviewMeshes.Num() == 0)
	{
		RebuildHangarPreview();
	}
	UpdateMissionProgress(DeltaSeconds);
}
