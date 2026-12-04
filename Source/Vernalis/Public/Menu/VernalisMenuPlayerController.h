#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "VernalisMenuPlayerController.generated.h"

class APostProcessVolume;
class SVernalisMainMenu;
class SWidget;

/**
 * Shows the start screen, frames the menu camera and slowly brings colour back
 * into the scene: the world starts nearly grey and saturates over a few seconds.
 *
 * Level setup (done by Scripts/Unreal/build_menu_level.py):
 *  - a CameraActor tagged "VernalisMenuCamera"
 *  - an unbound PostProcessVolume tagged "VernalisGrade"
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

	/** Seconds for the scene to go from grey to full colour. */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu", meta = (ClampMin = "0.1"))
	float ColourReturnSeconds = 10.f;

	/** Saturation at the start of the fade (0 = black and white). */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float StartSaturation = 0.08f;

	/** Slow sideways drift of the menu camera, in cm per second. */
	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Menu")
	float CameraDriftSpeed = 18.f;

private:
	void HandleBegin();
	void HandleQuit();
	void ApplySaturation(float Saturation) const;

	TSharedPtr<SVernalisMainMenu> MenuWidget;
	TSharedPtr<SWidget> ViewportWrapper;

	TWeakObjectPtr<APostProcessVolume> GradeVolume;
	TWeakObjectPtr<AActor> MenuCamera;

	float Elapsed = 0.f;
};
