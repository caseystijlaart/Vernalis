#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VernalisPlant.generated.h"

class AVernalisPlant;
class UStaticMesh;
class UStaticMeshComponent;
class UVernalisPlantSpecies;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnVernalisPlantChanged, AVernalisPlant*, Plant, int32, NewStage);

/**
 * A single plant in the world. Starts dormant (a seed or bulb waiting to be woken);
 * once woken it grows through the stages defined by its species and pushes the
 * grey back around itself through UVernalisSpreadSubsystem.
 */
UCLASS()
class VERNALIS_API AVernalisPlant : public AActor
{
	GENERATED_BODY()

public:
	AVernalisPlant();

	UFUNCTION(BlueprintCallable, Category = "Vernalis|Plant")
	void Wake();

	/** Moves to the next growth stage. Returns false when already fully grown. */
	UFUNCTION(BlueprintCallable, Category = "Vernalis|Plant")
	bool AdvanceStage();

	UFUNCTION(BlueprintCallable, Category = "Vernalis|Plant")
	void SetGrowthStage(int32 NewStage);

	UFUNCTION(BlueprintPure, Category = "Vernalis|Plant")
	bool IsDormant() const { return bDormant; }

	UFUNCTION(BlueprintPure, Category = "Vernalis|Plant")
	bool IsFullyGrown() const;

	UFUNCTION(BlueprintPure, Category = "Vernalis|Plant")
	UVernalisPlantSpecies* GetSpecies() const { return Species; }

	UPROPERTY(BlueprintAssignable, Category = "Vernalis|Plant")
	FOnVernalisPlantChanged OnStageChanged;

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Vernalis|Plant")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vernalis|Plant")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vernalis|Plant")
	TObjectPtr<UVernalisPlantSpecies> Species;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vernalis|Plant", meta = (ClampMin = "0"))
	int32 GrowthStage = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vernalis|Plant")
	bool bDormant = true;

	/** Used when the species has no mesh for the current stage yet. */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Plant")
	TSoftObjectPtr<UStaticMesh> PlaceholderMesh;

private:
	void RefreshVisuals();
	int32 NumStages() const;
};
