#include "AviPlayerController.h"
#include "AviAircraft.h"
#include "AviGameInstance.h"
#include "AviGameMode.h"
#include "AviHangarPawn.h"
#include "AviHUD.h"

AAviPlayerController::AAviPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}

void AAviPlayerController::BeginPlay()
{
	Super::BeginPlay();
	bShowMouseCursor = true;
	SetInputMode(FInputModeGameAndUI());
}

void AAviPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindAction(TEXT("PlacePart"), IE_Pressed, this, &AAviPlayerController::OnLeftClick);
	InputComponent->BindAction(TEXT("RemovePart"), IE_Pressed, this, &AAviPlayerController::OnRightPressed);
	InputComponent->BindAction(TEXT("RemovePart"), IE_Released, this, &AAviPlayerController::OnRightReleased);
	InputComponent->BindAction(TEXT("RotatePart"), IE_Pressed, this, &AAviPlayerController::OnRotate);
	InputComponent->BindAction(TEXT("ToggleMirror"), IE_Pressed, this, &AAviPlayerController::OnMirror);
	InputComponent->BindAction(TEXT("UndoBuild"), IE_Pressed, this, &AAviPlayerController::OnUndo);
	InputComponent->BindAction(TEXT("CyclePaint"), IE_Pressed, this, &AAviPlayerController::OnPaint);
	InputComponent->BindAction(TEXT("DeleteSelected"), IE_Pressed, this, &AAviPlayerController::OnDelete);
	InputComponent->BindAction(TEXT("Brake"), IE_Pressed, this, &AAviPlayerController::OnBrakePressed);
	InputComponent->BindAction(TEXT("Brake"), IE_Released, this, &AAviPlayerController::OnBrakeReleased);
	InputComponent->BindAction(TEXT("ToggleGear"), IE_Pressed, this, &AAviPlayerController::OnGear);
	InputComponent->BindAction(TEXT("ToggleCamera"), IE_Pressed, this, &AAviPlayerController::OnCamera);
	InputComponent->BindAction(TEXT("ToggleAutoSteer"), IE_Pressed, this, &AAviPlayerController::OnAutoSteer);
	InputComponent->BindAction(TEXT("ScoopWater"), IE_Pressed, this, &AAviPlayerController::OnScoop);
	InputComponent->BindAction(TEXT("DropWater"), IE_Pressed, this, &AAviPlayerController::OnDrop);
	InputComponent->BindAction(TEXT("PauseMenu"), IE_Pressed, this, &AAviPlayerController::OnPause);

	InputComponent->BindAxis(TEXT("Pitch"), this, &AAviPlayerController::Pitch);
	InputComponent->BindAxis(TEXT("Roll"), this, &AAviPlayerController::Roll);
	InputComponent->BindAxis(TEXT("Yaw"), this, &AAviPlayerController::Yaw);
	InputComponent->BindAxis(TEXT("Throttle"), this, &AAviPlayerController::Throttle);
	InputComponent->BindAxis(TEXT("LookYaw"), this, &AAviPlayerController::LookYaw);
	InputComponent->BindAxis(TEXT("LookPitch"), this, &AAviPlayerController::LookPitch);
	InputComponent->BindAxis(TEXT("HangarMoveForward"), this, &AAviPlayerController::HangarForward);
	InputComponent->BindAxis(TEXT("HangarMoveRight"), this, &AAviPlayerController::HangarRight);
	InputComponent->BindAxis(TEXT("HangarMoveUp"), this, &AAviPlayerController::HangarUp);
}

void AAviPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	AAviGameMode* Mode = GetWorld() ? GetWorld()->GetAuthGameMode<AAviGameMode>() : nullptr;
	UAviGameInstance* GI = GetGameInstance<UAviGameInstance>();
	if (!Mode)
	{
		return;
	}

	if (Mode->Phase == EAviGamePhase::Flight && Mode->Aircraft)
	{
		FlightInput.bBrake = bBrake;
		FlightInput.bGearDown = bGearDown;
		FlightInput.bAutoSteer = GI ? GI->bAutoSteer : true;
		FlightInput.bHardMode = GI && GI->IsHard();
		Mode->Aircraft->SetFlightInput(FlightInput);
	}
}

void AAviPlayerController::OnLeftClick()
{
	AAviHUD* Hud = Cast<AAviHUD>(GetHUD());
	AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>();
	if (!Hud || !Mode)
	{
		return;
	}
	float X = 0.f;
	float Y = 0.f;
	GetMousePosition(X, Y);
	const FString Hit = Hud->HitButton(FVector2D(X, Y));
	if (!Hit.IsEmpty())
	{
		Mode->HandleHudClick(Hit);
		return;
	}
	if (Mode->Phase == EAviGamePhase::Hangar)
	{
		Mode->PlaceUnderCursor();
	}
}

void AAviPlayerController::OnRightPressed()
{
	AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>();
	if (Mode && Mode->Phase == EAviGamePhase::Hangar)
	{
		Mode->RemoveUnderCursor();
	}
}

void AAviPlayerController::OnRightReleased() {}

void AAviPlayerController::OnRotate()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		if (Mode->Phase == EAviGamePhase::Flight)
		{
			Mode->ResetFlight();
		}
		else
		{
			Mode->RotatePlacement();
		}
	}
}

void AAviPlayerController::OnMirror()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		Mode->ToggleMirror();
	}
}

void AAviPlayerController::OnUndo()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		// Z is also used? Undo is bound to Z. Flight has no Z action.
		Mode->UndoBuild();
	}
}

void AAviPlayerController::OnPaint()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		Mode->CyclePaint();
	}
}

void AAviPlayerController::OnDelete()
{
	OnRightPressed();
}

void AAviPlayerController::OnBrakePressed() { bBrake = true; }
void AAviPlayerController::OnBrakeReleased() { bBrake = false; }

void AAviPlayerController::OnGear()
{
	bGearDown = !bGearDown;
}

void AAviPlayerController::OnCamera()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		if (Mode->Aircraft)
		{
			Mode->Aircraft->ToggleCamera();
		}
	}
}

void AAviPlayerController::OnAutoSteer()
{
	if (UAviGameInstance* GI = GetGameInstance<UAviGameInstance>())
	{
		GI->bAutoSteer = !GI->bAutoSteer;
		GI->StatusMessage = GI->bAutoSteer ? TEXT("Auto-steer on.") : TEXT("Auto-steer off.");
	}
}

void AAviPlayerController::OnScoop()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		Mode->ScoopOrDrop(false);
	}
}

void AAviPlayerController::OnDrop()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		Mode->ScoopOrDrop(true);
	}
}

void AAviPlayerController::OnPause()
{
	if (AAviGameMode* Mode = GetWorld()->GetAuthGameMode<AAviGameMode>())
	{
		Mode->TogglePause();
	}
}

void AAviPlayerController::Pitch(float Value) { FlightInput.Pitch = Value; }
void AAviPlayerController::Roll(float Value) { FlightInput.Roll = Value; }
void AAviPlayerController::Yaw(float Value) { FlightInput.Yaw = Value; }
void AAviPlayerController::Throttle(float Value) { FlightInput.ThrottleDelta = Value; }

void AAviPlayerController::LookYaw(float Value)
{
	AAviGameMode* Mode = GetWorld() ? GetWorld()->GetAuthGameMode<AAviGameMode>() : nullptr;
	if (!Mode || Mode->Phase != EAviGamePhase::Hangar)
	{
		return;
	}
	if (AAviHangarPawn* HangarPawn = Cast<AAviHangarPawn>(GetPawn()))
	{
		HangarPawn->AddLookYaw(Value);
	}
}

void AAviPlayerController::LookPitch(float Value)
{
	AAviGameMode* Mode = GetWorld() ? GetWorld()->GetAuthGameMode<AAviGameMode>() : nullptr;
	if (!Mode || Mode->Phase != EAviGamePhase::Hangar)
	{
		return;
	}
	if (AAviHangarPawn* HangarPawn = Cast<AAviHangarPawn>(GetPawn()))
	{
		HangarPawn->AddLookPitch(Value);
	}
}

void AAviPlayerController::HangarForward(float Value)
{
	if (AAviHangarPawn* Pawn = Cast<AAviHangarPawn>(GetPawn()))
	{
		Pawn->AddMoveForward(Value);
	}
}

void AAviPlayerController::HangarRight(float Value)
{
	if (AAviHangarPawn* Pawn = Cast<AAviHangarPawn>(GetPawn()))
	{
		Pawn->AddMoveRight(Value);
	}
}

void AAviPlayerController::HangarUp(float Value)
{
	if (AAviHangarPawn* Pawn = Cast<AAviHangarPawn>(GetPawn()))
	{
		Pawn->AddMoveUp(Value);
	}
}
