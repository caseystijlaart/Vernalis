#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VernalisMenuPlayerController.generated.h"

class SVernalisMainMenu;
class SWidget;

/**
 * Shows the start screen, frames the menu camera and brings colour back into
 * the scene: the world starts grey and life spreads out from the garden.
 *
 * Level setup (done by Scripts/Unreal/build_menu_level.py):
 *  - a CameraActor tagged "VernalisMenuCamera"
 *  - an actor tagged "VernalisSpreadOrigin" where the colour starts
 *  - an unbound PostProcessVolume tagged "VernalisGrade" (used by UVernalisSpreadSubsystem)
 */
UCLASS()
class VERNALIS_API AVernalisMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AVernalisMenuPlayerController();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Level opened by "Begin". */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu")
	FName FirstLevelName = TEXT("L_Greenhold");

	/** Seconds for the first, slow part of the spread (the visible front). */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu", meta = (ClampMin = "0.1"))
	float ColourReturnSeconds = 8.5f;

	/** Radius (cm) the spread reaches during the slow part. */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu")
	float GardenRadius = 7500.f;

	/** After the slow part the colour races out to the horizon at this speed (cm/s). */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu")
	float HorizonSpeed = 6000.f;

	/** Slow sideways drift of the menu camera, in cm per second. */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu")
	float CameraDriftSpeed = 18.f;

private:
	void HandleBegin();
	void HandleQuit();
	TSharedPtr<SVernalisMainMenu> MenuWidget;
	TSharedPtr<SWidget> ViewportWrapper;

	TWeakObjectPtr<AActor> MenuCamera;

	float Elapsed = 0.f;
};
