#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VernalisPlantSpecies.generated.h"

class UStaticMesh;

UENUM(BlueprintType)
enum class EVernalisSeason : uint8
{
	Spring,
	Summer,
	Autumn,
	Winter
};

UENUM(BlueprintType)
enum class EVernalisLight : uint8
{
	FullSun,
	PartialShade,
	Shade
};

UENUM(BlueprintType)
enum class EVernalisMoisture : uint8
{
	Dry,
	Moist,
	Wet
};

/** One visual stage of a plant's life, from first sprout to full bloom. */
USTRUCT(BlueprintType)
struct FVernalisGrowthStage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Growth")
	FText Name;

	/** Usually a Megaplants / Megascans mesh. Empty = placeholder mesh. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Growth")
	TSoftObjectPtr<UStaticMesh> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Growth", meta = (ClampMin = "0.01"))
	float Scale = 1.f;

	/** In-game days before the next stage. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Growth", meta = (ClampMin = "0.0"))
	float DaysToNextStage = 2.f;
};

/**
 * Everything the game knows about one species: names for the herbarium,
 * what it needs to wake up, and how it looks at each growth stage.
 * Create one per species (Scripts/Unreal/import_plant_species.py does this
 * from Data/plant_species.json).
 */
UCLASS(BlueprintType)
class VERNALIS_API UVernalisPlantSpecies : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// --- Identity (shown in the herbarium) ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FName SpeciesId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText CommonName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText DanishName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FText LatinName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity")
	FName Category;

	/** Ilse's note about this plant. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Identity", meta = (MultiLine = true))
	FText Lore;

	// --- What it needs to wake up ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Needs")
	EVernalisSeason WakeSeason = EVernalisSeason::Spring;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Needs")
	EVernalisLight Light = EVernalisLight::FullSun;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Needs")
	EVernalisMoisture Moisture = EVernalisMoisture::Moist;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Needs")
	FText Soil;

	/** Needs a frost period before it will flower (vernalization). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Needs")
	bool bNeedsColdPeriod = false;

	/** Grows better next to this species. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Needs")
	FName CompanionSpecies;

	// --- Looks ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Growth")
	TArray<FVernalisGrowthStage> GrowthStages;

	/** How far (cm) colour returns around this plant once it wakes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Growth", meta = (ClampMin = "0.0"))
	float LifeRadius = 1500.f;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId(TEXT("VernalisPlantSpecies"), SpeciesId.IsNone() ? GetFName() : SpeciesId);
	}
};
