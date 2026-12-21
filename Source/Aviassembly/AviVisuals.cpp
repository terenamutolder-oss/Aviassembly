#include "AviVisuals.h"
#include "AviPartCatalog.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"

UStaticMeshComponent* FAviVisuals::SpawnPartMesh(AActor* Owner, USceneComponent* AttachParent, const FAviPlacedPart& Placed, const FVector& LocalOrigin, bool bGhost)
{
	const FAviPartDef* Def = FAviPartCatalog::Find(Placed.PartId);
	if (!Owner || !Def)
	{
		return nullptr;
	}

	const FString Path = FString::Printf(TEXT("/Engine/BasicShapes/%s.%s"), *Def->MeshShape.ToString(), *Def->MeshShape.ToString());
	UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *Path);
	UStaticMeshComponent* Comp = NewObject<UStaticMeshComponent>(Owner);
	Comp->SetupAttachment(AttachParent ? AttachParent : Owner->GetRootComponent());
	Comp->SetStaticMesh(Mesh);
	Comp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Comp->RegisterComponent();

	const FIntVector Size = FAviPartCatalog::RotatedSize(*Def, Placed.YawSteps);
	const FVector CenterCells = FVector(Placed.Cell) + FVector(Size) * 0.5f;
	Comp->SetRelativeLocation((CenterCells - LocalOrigin) * AviGrid::CellSize);
	Comp->SetRelativeRotation(FRotator(0.f, Placed.YawSteps * 90.f, Def->Kind == EAviPartKind::Gear ? 90.f : 0.f));
	Comp->SetRelativeScale3D(Def->MeshScale * (bGhost ? 0.96f : 1.f));

	if (UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")))
	{
		UMaterialInstanceDynamic* Mid = UMaterialInstanceDynamic::Create(Base, Owner);
		FLinearColor Color = Placed.Paint.A > 0.f ? Placed.Paint : Def->Color;
		if (bGhost)
		{
			Color = FLinearColor(0.3f, 0.8f, 1.f);
		}
		Mid->SetVectorParameterValue(TEXT("Color"), Color);
		Comp->SetMaterial(0, Mid);
	}
	return Comp;
}

void FAviVisuals::ClearMeshes(TArray<TObjectPtr<UStaticMeshComponent>>& Meshes)
{
	for (UStaticMeshComponent* Mesh : Meshes)
	{
		if (Mesh)
		{
			Mesh->DestroyComponent();
		}
	}
	Meshes.Reset();
}
