#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "AviHUD.generated.h"

USTRUCT()
struct FAviHudButton
{
	GENERATED_BODY()

	UPROPERTY() FString Id;
	UPROPERTY() FString Label;
	UPROPERTY() FVector2D Min = FVector2D::ZeroVector;
	UPROPERTY() FVector2D Max = FVector2D::ZeroVector;
};

UCLASS()
class AVIASSEMBLY_API AAviHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
	FString HitButton(const FVector2D& Point) const;

private:
	void DrawButton(const FString& Id, const FString& Label, float X, float Y, float W, float H, const FLinearColor& Color);
	void DrawLabel(const FString& Text, float X, float Y, const FLinearColor& Color, float Scale = 1.1f);

	TArray<FAviHudButton> Buttons;
};
