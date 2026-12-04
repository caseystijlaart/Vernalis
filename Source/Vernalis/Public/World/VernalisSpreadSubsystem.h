#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VernalisSpreadSubsystem.generated.h"

class APostProcessVolume;
class UMaterialInstanceDynamic;
class UMaterialInterface;

/**
 * Owns the "colour is the progress bar" effect.
 *
 * A post-process material (M_PP_ColourSpread, built by
 * Scripts/Unreal/build_colour_spread.py) greys out the scene outside a circle
 * around Center. Because it works on the final image, every asset, including
 * Megascans and Megaplants, gets the effect without touching its materials.
 *
 * Needs an unbound PostProcessVolume tagged "VernalisGrade" in the level.
 */
UCLASS()
class VERNALIS_API UVernalisSpreadSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	UFUNCTION(BlueprintCallable, Category = "Vernalis|Spread")
	void SetCenter(const FVector& NewCenter);

	/** Sets the radius (cm). bInstant = false grows towards it at GrowSpeed. */
	UFUNCTION(BlueprintCallable, Category = "Vernalis|Spread")
	void SetRadius(float NewRadius, bool bInstant);

	/** Grows the living area so it covers Location plus Margin. */
	UFUNCTION(BlueprintCallable, Category = "Vernalis|Spread")
	void ExpandToInclude(const FVector& Location, float Margin);

	UFUNCTION(BlueprintPure, Category = "Vernalis|Spread")
	float GetRadius() const { return Radius; }

	UFUNCTION(BlueprintPure, Category = "Vernalis|Spread")
	FVector GetCenter() const { return Center; }

	/** How fast the living area grows towards its target, cm per second. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vernalis|Spread")
	float GrowSpeed = 600.f;

private:
	void PushParameters();

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> SpreadMID;

	FVector Center = FVector::ZeroVector;
	float Radius = 0.f;
	float TargetRadius = 0.f;
};
