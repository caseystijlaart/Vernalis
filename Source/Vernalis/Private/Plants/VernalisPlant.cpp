#include "Plants/VernalisPlant.h"

#include "Plants/VernalisPlantSpecies.h"
#include "World/VernalisSpreadSubsystem.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"

AVernalisPlant::AVernalisPlant()
{
	PrimaryActorTick.bCanEverTick = false;

	// Separate root so stage scaling never overrides the scale set in the level.
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Mesh->SetCanEverAffectNavigation(false);

	PlaceholderMesh = TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Engine/BasicShapes/Cone.Cone")));
}

void AVernalisPlant::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RefreshVisuals();
}

int32 AVernalisPlant::NumStages() const
{
	return Species ? Species->GrowthStages.Num() : 0;
}

bool AVernalisPlant::IsFullyGrown() const
{
	return !bDormant && GrowthStage >= NumStages() - 1;
}

void AVernalisPlant::Wake()
{
	if (!bDormant)
	{
		return;
	}

	bDormant = false;
	GrowthStage = 0;
	RefreshVisuals();

	if (UWorld* World = GetWorld())
	{
		if (UVernalisSpreadSubsystem* Spread = World->GetSubsystem<UVernalisSpreadSubsystem>())
		{
			Spread->ExpandToInclude(GetActorLocation(), Species ? Species->LifeRadius : 1500.f);
		}
	}

	OnStageChanged.Broadcast(this, GrowthStage);
}

bool AVernalisPlant::AdvanceStage()
{
	if (bDormant || IsFullyGrown())
	{
		return false;
	}

	SetGrowthStage(GrowthStage + 1);
	return true;
}

void AVernalisPlant::SetGrowthStage(const int32 NewStage)
{
	const int32 Clamped = FMath::Clamp(NewStage, 0, FMath::Max(0, NumStages() - 1));
	if (Clamped == GrowthStage)
	{
		return;
	}

	GrowthStage = Clamped;
	RefreshVisuals();
	OnStageChanged.Broadcast(this, GrowthStage);
}

void AVernalisPlant::RefreshVisuals()
{
	UStaticMesh* StageMesh = nullptr;
	float Scale = 1.f;

	if (Species && Species->GrowthStages.IsValidIndex(GrowthStage))
	{
		const FVernalisGrowthStage& Stage = Species->GrowthStages[GrowthStage];
		StageMesh = Stage.Mesh.LoadSynchronous();
		Scale = Stage.Scale;
	}

	if (!StageMesh)
	{
		// Placeholder cone, sized by stage so growth is still readable.
		StageMesh = PlaceholderMesh.LoadSynchronous();
		Scale = 0.3f + 0.25f * GrowthStage;
	}

	// A dormant plant is only a small mound of its first stage.
	if (bDormant)
	{
		Scale *= 0.35f;
	}

	Mesh->SetStaticMesh(StageMesh);
	Mesh->SetRelativeScale3D(FVector(Scale));
}
