#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VernalisHerbariumSubsystem.generated.h"

class UVernalisPlantSpecies;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnVernalisSpeciesRecorded, UVernalisPlantSpecies* /*Species*/);

/** The player's collection book: every species woken so far, in order found. */
UCLASS()
class VERNALIS_API UVernalisHerbariumSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Adds a species. Returns true if it was new. */
	UFUNCTION(BlueprintCallable, Category = "Vernalis|Herbarium")
	bool RecordSpecies(UVernalisPlantSpecies* Species);

	UFUNCTION(BlueprintPure, Category = "Vernalis|Herbarium")
	bool HasSpecies(const UVernalisPlantSpecies* Species) const { return Recorded.Contains(Species); }

	const TArray<TObjectPtr<UVernalisPlantSpecies>>& GetRecorded() const { return Recorded; }

	FOnVernalisSpeciesRecorded OnSpeciesRecorded;

private:
	UPROPERTY()
	TArray<TObjectPtr<UVernalisPlantSpecies>> Recorded;
};
