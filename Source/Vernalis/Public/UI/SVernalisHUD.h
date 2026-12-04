#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class AVernalisPlant;
class SScrollBox;
class STextBlock;
class SWidget;
class UVernalisPlantSpecies;

/**
 * Code-only gameplay HUD:
 *  - a small crosshair dot
 *  - a prompt for the plant under the crosshair ("E  Wake  Cornflower")
 *  - a discovery card when a new species is recorded
 *  - the herbarium panel (Tab)
 */
class VERNALIS_API SVernalisHUD : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVernalisHUD) {}
		SLATE_ATTRIBUTE(AVernalisPlant*, FocusedPlant)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	virtual void Tick(const FGeometry& AllottedGeometry, double InCurrentTime, float InDeltaTime) override;

	void ShowDiscovery(const UVernalisPlantSpecies* Species);
	void SetHerbarium(const TArray<TObjectPtr<UVernalisPlantSpecies>>& Recorded);
	void ToggleHerbarium();

private:
	FText GetPromptText() const;
	EVisibility GetPromptVisibility() const;
	FLinearColor GetDiscoveryColour() const;

	TSharedRef<SWidget> MakeHerbariumEntry(const UVernalisPlantSpecies* Species) const;

	TAttribute<AVernalisPlant*> FocusedPlant;

	TSharedPtr<STextBlock> DiscoveryTitle;
	TSharedPtr<STextBlock> DiscoveryLatin;
	TSharedPtr<SScrollBox> HerbariumList;
	TSharedPtr<STextBlock> HerbariumCount;

	float DiscoveryTimeLeft = 0.f;
	bool bHerbariumOpen = false;

	FSlateBrush PanelBrush;
	FSlateBrush DotBrush;
	FSlateBrush RuleBrush;
};
