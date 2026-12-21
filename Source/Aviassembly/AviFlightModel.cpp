#include "AviFlightModel.h"

namespace
{
	constexpr float Rho = 1.225f;
	constexpr float Gravity = 980.f;
	constexpr float ClMax = 1.35f;
	constexpr float StallAoA = 16.f;

	float EngineEfficiency(float AirspeedMs, float OptimalSpeed)
	{
		const float Delta = FMath::Abs(AirspeedMs - OptimalSpeed) / FMath::Max(OptimalSpeed, 1.f);
		return FMath::Clamp(1.f - Delta * 0.45f, 0.35f, 1.f);
	}
}

void FAviFlightModel::ResetOnRunway(FAviFlightState& State, const FAviAircraftStats& Stats, const FVector& RunwayStart, float RunwayYaw)
{
	State = FAviFlightState();
	State.Position = RunwayStart;
	State.Rotation = FRotator(0.f, RunwayYaw, 0.f);
	State.Fuel = Stats.FuelCapacity;
	State.bOnGround = true;
	State.Throttle = 0.f;
}

void FAviFlightModel::Step(
	FAviFlightState& State,
	const FAviAircraftStats& Stats,
	const FAviFlightInput& Input,
	const FAviGroundSample& Ground,
	float DeltaSeconds)
{
	if (State.bCrashed || DeltaSeconds <= 0.f)
	{
		return;
	}

	const float Dt = FMath::Min(DeltaSeconds, 0.05f);
	State.Throttle = FMath::Clamp(State.Throttle + Input.ThrottleDelta * Dt, 0.f, 1.f);
	if (Input.bBrake && State.Throttle > 0.f && !State.bOnGround)
	{
		State.Throttle = FMath::Max(0.f, State.Throttle - Dt * 1.4f);
	}

	const FRotationMatrix Basis(State.Rotation);
	const FVector Forward = Basis.GetUnitAxis(EAxis::X);
	const FVector Right = Basis.GetUnitAxis(EAxis::Y);
	const FVector Up = Basis.GetUnitAxis(EAxis::Z);

	const FVector VelocityMs = State.Velocity / 100.f;
	const float SpeedMs = VelocityMs.Size();
	State.AirspeedMs = SpeedMs;
	State.VerticalSpeedMs = VelocityMs.Z;
	State.AltitudeM = (State.Position.Z - Ground.HeightCm) / 100.f;

	const float ForwardSpeed = FVector::DotProduct(VelocityMs, Forward);
	const float VerticalBody = FVector::DotProduct(VelocityMs, Up);
	State.AngleOfAttackDeg = FMath::RadiansToDegrees(FMath::Atan2(-VerticalBody, FMath::Max(FMath::Abs(ForwardSpeed), 1.f))) * FMath::Sign(ForwardSpeed == 0.f ? 1.f : ForwardSpeed);
	if (ForwardSpeed < 0.f)
	{
		State.AngleOfAttackDeg = 0.f;
	}

	const bool bGearOut = Input.bGearDown || !Stats.bHasRetractableGear;
	const float GearDrag = bGearOut ? 0.035f * FMath::Max(Stats.WheelCount, 1) : 0.f;
	const float Induced = Stats.WingArea > 0.1f ? 0.045f : 0.2f;
	const float Parasite = 0.028f + GearDrag + (State.Water > 0.f ? 0.02f : 0.f);
	const float Cl = FMath::Clamp(State.AngleOfAttackDeg / 12.f, -0.6f, ClMax);
	State.bStalled = !State.bOnGround && (FMath::Abs(State.AngleOfAttackDeg) > StallAoA || (SpeedMs < Stats.StallSpeedMs * 0.92f && SpeedMs > 4.f));
	const float LiftCl = State.bStalled ? Cl * 0.35f : Cl;

	const float Q = 0.5f * Rho * SpeedMs * SpeedMs;
	const float LiftN = Q * Stats.WingArea * LiftCl;
	const float DragN = Q * (Parasite + Induced * LiftCl * LiftCl) * FMath::Max(Stats.WingArea, 1.f);

	float ThrustN = 0.f;
	if (State.Fuel > 0.f && !State.bPropBroken)
	{
		float Throttle = State.Throttle;
		if (Stats.bHasAfterburner && Throttle > 0.8f)
		{
			Throttle = 0.8f + (Throttle - 0.8f) * 1.8f;
		}
		ThrustN = Stats.MaxThrustN * Throttle * EngineEfficiency(FMath::Max(ForwardSpeed, 0.f), Stats.OptimalSpeed);
		const float Burn = Stats.FuelBurn * FMath::Max(State.Throttle, 0.05f) * (Stats.bHasAfterburner && State.Throttle > 0.8f ? 2.4f : 1.f);
		State.Fuel = FMath::Max(0.f, State.Fuel - Burn * Dt);
	}
	else if (State.Fuel <= 0.f)
	{
		State.Throttle = 0.f;
	}

	if (Input.bBrake && State.bOnGround)
	{
		ThrustN *= 0.15f;
	}

	const float Mass = FMath::Max(Stats.TotalMassKg + State.Water * 1.f, 50.f);
	FVector Accel = FVector(0.f, 0.f, -Gravity);
	Accel += Forward * (ThrustN / Mass) * 100.f;
	if (SpeedMs > 0.4f)
	{
		Accel += Up * (LiftN / Mass) * 100.f;
		Accel += (-VelocityMs.GetSafeNormal()) * (DragN / Mass) * 100.f;
	}

	const float Control = FMath::Clamp(Stats.ControlPower / FMath::Max(Stats.WingArea, 1.f), 0.35f, 1.6f);
	const float Authority = FMath::Clamp(SpeedMs / FMath::Max(Stats.StallSpeedMs, 8.f), 0.15f, 1.25f) * Control;
	const float Heaviness = FMath::Clamp(420.f / Mass, 0.45f, 1.2f);

	float PitchRate = Input.Pitch * 55.f * Authority * Heaviness;
	float RollRate = Input.Roll * 80.f * Authority * Heaviness;
	float YawRate = Input.Yaw * 28.f * Authority * Heaviness;
	if (Input.bAutoSteer && !State.bOnGround)
	{
		YawRate += State.Rotation.Roll * 0.35f;
		RollRate += -State.Rotation.Roll * 0.25f;
	}
	if (State.bStalled)
	{
		PitchRate *= 0.45f;
		RollRate *= 0.4f;
		State.AngularVelocity.Y += 18.f * Dt;
	}

	State.AngularVelocity.X = FMath::FInterpTo(State.AngularVelocity.X, RollRate, Dt, 6.f);
	State.AngularVelocity.Y = FMath::FInterpTo(State.AngularVelocity.Y, PitchRate, Dt, 5.f);
	State.AngularVelocity.Z = FMath::FInterpTo(State.AngularVelocity.Z, YawRate, Dt, 4.f);

	State.Rotation.Roll += State.AngularVelocity.X * Dt;
	State.Rotation.Pitch += State.AngularVelocity.Y * Dt;
	State.Rotation.Yaw += State.AngularVelocity.Z * Dt;
	State.Rotation.Normalize();

	if (State.bOnGround)
	{
		State.Rotation.Pitch = FMath::Clamp(State.Rotation.Pitch, -4.f, 12.f);
		State.Rotation.Roll = FMath::FInterpTo(State.Rotation.Roll, 0.f, Dt, 8.f);
		const float Steer = (Input.Yaw + (Input.bAutoSteer ? Input.Roll * 0.65f : 0.f)) * 40.f * FMath::Clamp(SpeedMs / 12.f, 0.f, 1.f);
		State.Rotation.Yaw += Steer * Dt;

		const FVector GroundForward = FRotationMatrix(FRotator(0.f, State.Rotation.Yaw, 0.f)).GetUnitAxis(EAxis::X);
		FVector Horizontal(State.Velocity.X, State.Velocity.Y, 0.f);
		const float Along = FVector::DotProduct(Horizontal, GroundForward);
		FVector Lateral = Horizontal - GroundForward * Along;
		const float Friction = FMath::Clamp(Stats.WheelFriction, 0.25f, 1.f);
		Lateral *= FMath::Clamp(1.f - Dt * (4.f + Friction * 6.f), 0.f, 1.f);
		float NewAlong = Along + (ThrustN / Mass) * 100.f * Dt;
		if (Input.bBrake)
		{
			NewAlong = FMath::FInterpTo(NewAlong, 0.f, Dt, 3.2f);
		}
		else
		{
			NewAlong = FMath::FInterpTo(NewAlong, 0.f, Dt, 0.12f * Friction);
		}
		Horizontal = GroundForward * NewAlong + Lateral;
		State.Velocity.X = Horizontal.X;
		State.Velocity.Y = Horizontal.Y;
		State.Velocity.Z = 0.f;

		const float GroundSpeedMs = Horizontal.Size() / 100.f;
		const float GroundLiftN = 0.5f * Rho * GroundSpeedMs * GroundSpeedMs * Stats.WingArea * 0.7f;
		const bool bCanLift = GroundSpeedMs > Stats.StallSpeedMs * 1.05f && Input.Pitch > 0.15f && GroundLiftN > Mass * 9.81f * 0.8f;
		if (bCanLift && !Ground.bWater)
		{
			State.bOnGround = false;
		}
		else if (bCanLift && Ground.bWater && Stats.PontoonCount >= 2)
		{
			State.bOnGround = false;
			State.bOnWater = false;
		}
	}
	else
	{
		State.Velocity += Accel * Dt;
	}

	State.Position += State.Velocity * Dt;

	const float Clearance = State.Position.Z - Ground.HeightCm;
	const float GearHeight = bGearOut ? 90.f : 40.f;
	const bool bNearSurface = Clearance <= GearHeight + 30.f;

	if (bNearSurface)
	{
		const float Impact = -State.Velocity.Z / 100.f;
		State.LastImpactMs = FMath::Max(State.LastImpactMs, Impact);

		if (Ground.bWater)
		{
			if (Stats.PontoonCount >= 2 && Impact < 7.f && FMath::Abs(State.Rotation.Roll) < 25.f)
			{
				State.Position.Z = Ground.HeightCm + GearHeight;
				State.Velocity.Z = 0.f;
				State.bOnGround = true;
				State.bOnWater = true;
			}
			else if (Impact > 3.5f || Stats.PontoonCount < 2)
			{
				State.bCrashed = true;
			}
		}
		else
		{
			const bool bGentle = Impact < 6.5f && FMath::Abs(State.Rotation.Roll) < 28.f && State.Rotation.Pitch < 18.f && State.Rotation.Pitch > -12.f;
			const bool bGearOk = bGearOut && (Stats.WheelCount >= 2);
			if (bGentle && bGearOk)
			{
				State.Position.Z = Ground.HeightCm + GearHeight;
				State.Velocity.Z = 0.f;
				State.bOnGround = true;
				State.bOnWater = false;
			}
			else if (Impact > 2.2f || Clearance < 20.f)
			{
				if (Input.bHardMode && Stats.EngineCount > 0 && Impact > 4.f)
				{
					State.bPropBroken = true;
				}
				State.bCrashed = true;
			}
		}
	}
	else
	{
		State.bOnGround = false;
		State.bOnWater = false;
		State.LastImpactMs = 0.f;
	}

	if (State.Position.Z < -2000.f)
	{
		State.bCrashed = true;
	}

	(void)Right;
}
