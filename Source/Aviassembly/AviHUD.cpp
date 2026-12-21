#include "AviHUD.h"
#include "AviGameMode.h"
#include "AviGameInstance.h"
#include "AviPartCatalog.h"
#include "AviAircraft.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

void AAviHUD::DrawLabel(const FString& Text, float X, float Y, const FLinearColor& Color, float Scale)
{
	if (Canvas)
	{
		Canvas->SetDrawColor(Color.ToFColor(true));
		FCanvasTextItem Item(FVector2D(X, Y), FText::FromString(Text), GEngine->GetMediumFont(), Color);
		Item.Scale = FVector2D(Scale, Scale);
		Canvas->DrawItem(Item);
	}
}

void AAviHUD::DrawButton(const FString& Id, const FString& Label, float X, float Y, float W, float H, const FLinearColor& Color)
{
	if (!Canvas)
	{
		return;
	}
	FCanvasTileItem Tile(FVector2D(X, Y), FVector2D(W, H), Color);
	Tile.BlendMode = SE_BLEND_Translucent;
	Canvas->DrawItem(Tile);
	DrawLabel(Label, X + 12.f, Y + 8.f, FLinearColor::White, 1.05f);

	FAviHudButton Button;
	Button.Id = Id;
	Button.Label = Label;
	Button.Min = FVector2D(X, Y);
	Button.Max = FVector2D(X + W, Y + H);
	Buttons.Add(Button);
}

FString AAviHUD::HitButton(const FVector2D& Point) const
{
	for (int32 Index = Buttons.Num() - 1; Index >= 0; --Index)
	{
		const FAviHudButton& Button = Buttons[Index];
		if (Point.X >= Button.Min.X && Point.X <= Button.Max.X && Point.Y >= Button.Min.Y && Point.Y <= Button.Max.Y)
		{
			return Button.Id;
		}
	}
	return FString();
}

void AAviHUD::DrawHUD()
{
	Super::DrawHUD();
	Buttons.Reset();

	AAviGameMode* Mode = GetWorld() ? GetWorld()->GetAuthGameMode<AAviGameMode>() : nullptr;
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!Mode || !GI || !Canvas)
	{
		return;
	}

	const float W = Canvas->SizeX;
	const float H = Canvas->SizeY;

	if (Mode->Phase == EAviGamePhase::MainMenu)
	{
		DrawRect(FLinearColor(0.02f, 0.04f, 0.07f, 0.72f), 0.f, 0.f, W, H);
		DrawLabel(TEXT("AVIASSEMBLY"), W * 0.5f - 160.f, H * 0.18f, FLinearColor(0.95f, 0.82f, 0.4f), 2.2f);
		DrawLabel(TEXT("Build a plane. Fly the islands. Bring the cargo home."), W * 0.5f - 250.f, H * 0.18f + 54.f, FLinearColor::White, 1.1f);
		DrawButton(TEXT("campaign"), TEXT("Campaign"), W * 0.5f - 140.f, H * 0.40f, 280.f, 42.f, FLinearColor(0.15f, 0.38f, 0.62f, 0.95f));
		DrawButton(TEXT("creative"), TEXT("Creative"), W * 0.5f - 140.f, H * 0.40f + 54.f, 280.f, 42.f, FLinearColor(0.18f, 0.46f, 0.32f, 0.95f));
		DrawButton(TEXT("hard"), TEXT("Hard Mode"), W * 0.5f - 140.f, H * 0.40f + 108.f, 280.f, 42.f, FLinearColor(0.55f, 0.22f, 0.18f, 0.95f));
		DrawButton(TEXT("continue"), TEXT("Continue"), W * 0.5f - 140.f, H * 0.40f + 162.f, 280.f, 42.f, FLinearColor(0.25f, 0.25f, 0.28f, 0.95f));
		DrawLabel(TEXT("Unofficial recreation. Original parts, islands, and flight model."), 24.f, H - 36.f, FLinearColor(0.8f, 0.8f, 0.8f), 0.95f);
		return;
	}

	DrawLabel(FString::Printf(TEXT("Coins %d    Research tier %d    Missions %d"), GI->Money, GI->ResearchTier, GI->MissionsCompleted), 20.f, 16.f, FLinearColor::White, 1.15f);
	if (!GI->StatusMessage.IsEmpty())
	{
		DrawLabel(GI->StatusMessage, 20.f, 42.f, FLinearColor(1.f, 0.85f, 0.4f), 1.05f);
	}

	if (Mode->Phase == EAviGamePhase::Hangar)
	{
		DrawLabel(TEXT("HANGAR"), 20.f, 70.f, FLinearColor(0.7f, 0.9f, 1.f), 1.4f);
		DrawLabel(TEXT("Left click place   Right click remove   R rotate   M mirror   Z undo   P paint"), 20.f, 98.f, FLinearColor(0.85f, 0.85f, 0.85f), 0.95f);
		DrawLabel(TEXT("WASD moves the camera, Space and Ctrl change height, mouse looks around."), 20.f, 118.f, FLinearColor(0.7f, 0.7f, 0.7f), 0.9f);

		const TArray<const FAviPartDef*> Parts = FAviPartCatalog::Unlocked(GI->ResearchTier, GI->IsCreative());
		float Y = 150.f;
		for (const FAviPartDef* Def : Parts)
		{
			const bool bSelected = Mode->SelectedPartId == Def->Id;
			const FString Label = FString::Printf(TEXT("%s  %d kg  %d c"), *Def->DisplayName, FMath::RoundToInt(Def->MassKg), Def->Cost);
			DrawButton(FString::Printf(TEXT("part:%s"), *Def->Id.ToString()), Label, 20.f, Y, 280.f, 28.f, bSelected ? FLinearColor(0.2f, 0.45f, 0.7f, 0.95f) : FLinearColor(0.08f, 0.1f, 0.14f, 0.85f));
			Y += 32.f;
		}

		const FAviAircraftStats Stats = GI->Design.ComputeStats(GI->Design.ComputeStats(0.f, 0.f).FuelCapacity, Mode->LoadedCargoKg);
		DrawLabel(FString::Printf(TEXT("Mass %.0f kg   Wing %.1f m2   Thrust %.0f N"), Stats.TotalMassKg, Stats.WingArea, Stats.MaxThrustN), 20.f, H - 118.f, FLinearColor::White, 1.05f);
		DrawLabel(FString::Printf(TEXT("Fuel %.0f   Cargo %.0f / %.0f kg   Stall %.0f m/s   Range ~%.0f km"), Stats.FuelCapacity, Mode->LoadedCargoKg, Stats.CargoCapacityKg, Stats.StallSpeedMs, Stats.EstimatedRangeKm), 20.f, H - 94.f, FLinearColor::White, 1.05f);
		DrawLabel(FString::Printf(TEXT("Mirror %s   Yaw %d deg   Selected %s"), Mode->bMirror ? TEXT("on") : TEXT("off"), Mode->PlacementYaw * 90, *Mode->SelectedPartId.ToString()), 20.f, H - 70.f, FLinearColor(0.8f, 0.9f, 1.f), 1.0f);

		DrawButton(TEXT("fly"), TEXT("Test Flight"), W - 200.f, H - 160.f, 180.f, 36.f, FLinearColor(0.16f, 0.48f, 0.28f, 0.95f));
		DrawButton(TEXT("save"), TEXT("Save Design"), W - 200.f, H - 116.f, 180.f, 36.f, FLinearColor(0.2f, 0.3f, 0.45f, 0.95f));
		DrawButton(TEXT("research"), TEXT("Research"), W - 200.f, H - 72.f, 180.f, 36.f, FLinearColor(0.4f, 0.3f, 0.15f, 0.95f));
		DrawButton(TEXT("starter"), TEXT("Starter Plane"), W - 390.f, H - 72.f, 170.f, 36.f, FLinearColor(0.25f, 0.25f, 0.28f, 0.95f));

		float MissionY = 70.f;
		for (const FAviMission& Mission : GI->Missions)
		{
			if (Mission.bCompleted)
			{
				continue;
			}
			const FString Label = FString::Printf(TEXT("%s  +%d"), *Mission.Title, Mission.Reward);
			DrawButton(FString::Printf(TEXT("mission:%s"), *Mission.Id), Label, W - 360.f, MissionY, 340.f, 30.f, Mission.bAccepted ? FLinearColor(0.45f, 0.35f, 0.12f, 0.95f) : FLinearColor(0.1f, 0.12f, 0.16f, 0.9f));
			MissionY += 34.f;
		}
		return;
	}

	if (Mode->Phase == EAviGamePhase::Flight || Mode->Phase == EAviGamePhase::Paused)
	{
		if (AAviAircraft* Plane = Mode->Aircraft)
		{
			const FAviFlightState& S = Plane->GetState();
			DrawLabel(FString::Printf(TEXT("SPD %3.0f m/s"), S.AirspeedMs), 20.f, H - 150.f, FLinearColor::White, 1.2f);
			DrawLabel(FString::Printf(TEXT("ALT %3.0f m"), S.AltitudeM), 20.f, H - 124.f, FLinearColor::White, 1.2f);
			DrawLabel(FString::Printf(TEXT("VS  %3.0f m/s"), S.VerticalSpeedMs), 20.f, H - 98.f, FLinearColor::White, 1.2f);
			DrawLabel(FString::Printf(TEXT("THR %3.0f%%   FUEL %3.0f"), S.Throttle * 100.f, S.Fuel), 20.f, H - 72.f, FLinearColor::White, 1.2f);
			DrawLabel(FString::Printf(TEXT("HDG %3.0f"), Plane->GetActorRotation().Yaw), 20.f, H - 46.f, FLinearColor::White, 1.2f);
			if (S.bStalled)
			{
				DrawLabel(TEXT("STALL"), W * 0.5f - 40.f, 80.f, FLinearColor(1.f, 0.3f, 0.2f), 1.8f);
			}
			if (S.bCrashed)
			{
				DrawLabel(TEXT("CRASHED  -  press R to reset"), W * 0.5f - 160.f, H * 0.4f, FLinearColor(1.f, 0.4f, 0.3f), 1.5f);
			}
			if (S.Water > 0.f)
			{
				DrawLabel(FString::Printf(TEXT("WATER %.0f"), S.Water), 220.f, H - 72.f, FLinearColor(0.4f, 0.7f, 1.f), 1.1f);
			}
		}

		DrawLabel(Mode->FlightHint, W * 0.5f - 220.f, 48.f, FLinearColor(0.9f, 0.95f, 1.f), 1.05f);
		DrawLabel(TEXT("W/S pitch  A/D roll  Q/E yaw  Shift/Ctrl throttle  Space brake  G gear  F scoop  V drop  C camera  X auto-steer"), 20.f, H - 22.f, FLinearColor(0.75f, 0.75f, 0.75f), 0.9f);

		if (Mode->Phase == EAviGamePhase::Paused)
		{
			DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.55f), 0.f, 0.f, W, H);
			DrawButton(TEXT("resume"), TEXT("Resume"), W * 0.5f - 120.f, H * 0.4f, 240.f, 40.f, FLinearColor(0.15f, 0.4f, 0.55f, 0.95f));
			DrawButton(TEXT("hangar"), TEXT("Return to Hangar"), W * 0.5f - 120.f, H * 0.4f + 52.f, 240.f, 40.f, FLinearColor(0.25f, 0.25f, 0.3f, 0.95f));
			DrawButton(TEXT("menu"), TEXT("Main Menu"), W * 0.5f - 120.f, H * 0.4f + 104.f, 240.f, 40.f, FLinearColor(0.3f, 0.18f, 0.18f, 0.95f));
		}
		return;
	}

	if (Mode->Phase == EAviGamePhase::Result)
	{
		DrawRect(FLinearColor(0.02f, 0.03f, 0.05f, 0.7f), 0.f, 0.f, W, H);
		DrawLabel(Mode->ResultTitle, W * 0.5f - 180.f, H * 0.32f, FLinearColor(1.f, 0.86f, 0.4f), 1.8f);
		DrawLabel(Mode->ResultBody, W * 0.5f - 220.f, H * 0.32f + 50.f, FLinearColor::White, 1.15f);
		DrawButton(TEXT("hangar"), TEXT("Back to Hangar"), W * 0.5f - 120.f, H * 0.55f, 240.f, 42.f, FLinearColor(0.16f, 0.4f, 0.3f, 0.95f));
	}
}
