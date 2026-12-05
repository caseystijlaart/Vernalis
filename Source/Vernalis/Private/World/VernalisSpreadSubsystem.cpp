#include "World/VernalisSpreadSubsystem.h"

#include "Vernalis.h"

#include "Engine/PostProcessVolume.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

namespace
{
	const FName GradeVolumeTag(TEXT("VernalisGrade"));
	const TCHAR* SpreadMaterialPath = TEXT("/Game/Vernalis/Materials/PP/M_PP_ColourSpread.M_PP_ColourSpread");
	const FName CenterParam(TEXT("SpreadCenter"));
	const FName RadiusParam(TEXT("SpreadRadius"));
	const FName SkyLifeParam(TEXT("SkyLife"));
}

bool UVernalisSpreadSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	const UWorld* World = Cast<UWorld>(Outer);
	return World && (World->WorldType == EWorldType::Game || World->WorldType == EWorldType::PIE);
}

void UVernalisSpreadSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, SpreadMaterialPath);
	if (!BaseMaterial)
	{
		UE_LOG(LogVernalis, Warning, TEXT("Colour spread material missing. Run Scripts/Unreal/build_colour_spread.py."));
		return;
	}

	for (TActorIterator<APostProcessVolume> It(&InWorld); It; ++It)
	{
		if (It->ActorHasTag(GradeVolumeTag))
		{
			SpreadMID = UMaterialInstanceDynamic::Create(BaseMaterial, this);
			It->Settings.WeightedBlendables.Array.Add(FWeightedBlendable(1.f, SpreadMID));
			break;
		}
	}

	if (!SpreadMID)
	{
		UE_LOG(LogVernalis, Warning, TEXT("No PostProcessVolume tagged '%s'; colour spread disabled."), *GradeVolumeTag.ToString());
	}

	PushParameters();
}

void UVernalisSpreadSubsystem::Tick(const float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!FMath::IsNearlyEqual(Radius, TargetRadius))
	{
		Radius = FMath::FInterpConstantTo(Radius, TargetRadius, DeltaTime, GrowSpeed);
		PushParameters();
	}
}

TStatId UVernalisSpreadSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UVernalisSpreadSubsystem, STATGROUP_Tickables);
}

void UVernalisSpreadSubsystem::SetCenter(const FVector& NewCenter)
{
	Center = NewCenter;
	PushParameters();
}

void UVernalisSpreadSubsystem::SetRadius(const float NewRadius, const bool bInstant)
{
	TargetRadius = FMath::Max(0.f, NewRadius);
	if (bInstant)
	{
		Radius = TargetRadius;
		PushParameters();
	}
}

void UVernalisSpreadSubsystem::ExpandToInclude(const FVector& Location, const float Margin)
{
	const float Needed = FVector::Dist2D(Center, Location) + Margin;
	if (Needed > TargetRadius)
	{
		SetRadius(Needed, false);
	}
}

void UVernalisSpreadSubsystem::PushParameters()
{
	if (SpreadMID)
	{
		SpreadMID->SetVectorParameterValue(CenterParam, FLinearColor(Center.X, Center.Y, Center.Z, 0.f));
		SpreadMID->SetScalarParameterValue(RadiusParam, Radius);
		const float Progress = WorldRadius > 0.f ? FMath::Clamp(Radius / WorldRadius, 0.f, 1.f) : 1.f;
		SpreadMID->SetScalarParameterValue(SkyLifeParam, FMath::Lerp(MinSkyLife, 1.f, Progress));
	}
}
