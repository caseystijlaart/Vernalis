#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VernalisPlayerController.generated.h"

class SVernalisHUD;
class SWidget;
class UVernalisPlantSpecies;

/**
 * Gameplay controller: shows the HUD (crosshair, plant prompt, discovery toast,
 * herbarium) and sets the starting size of the living area around the garden.
 */
UCLASS()
class VERNALIS_API AVernalisPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void ToggleHerbarium();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Radius (cm) of colour around the spread origin when the game starts. */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|World")
	float StartingLifeRadius = 1200.f;

private:
	void HandleSpeciesRecorded(UVernalisPlantSpecies* Species);

	TSharedPtr<SVernalisHUD> HUDWidget;
	TSharedPtr<SWidget> ViewportWrapper;
	FDelegateHandle RecordedHandle;
};
