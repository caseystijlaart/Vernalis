#include "UI/SVernalisHUD.h"

#include "Plants/VernalisPlant.h"
#include "Plants/VernalisPlantSpecies.h"

#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "VernalisHUD"

namespace VernalisHUDStyle
{
	const FLinearColor Ink(0.96f, 0.94f, 0.88f, 1.0f);
	const FLinearColor InkQuiet(0.96f, 0.94f, 0.88f, 0.62f);
	const FLinearColor Moss(0.55f, 0.68f, 0.38f, 1.0f);

	FSlateFontInfo Font(const int32 Size, const FName Typeface = TEXT("Regular"), const int32 LetterSpacing = 0)
	{
		FSlateFontInfo Info = FCoreStyle::GetDefaultFontStyle(Typeface, Size);
		Info.LetterSpacing = LetterSpacing;
		return Info;
	}

	constexpr float DiscoverySeconds = 4.5f;
}

void SVernalisHUD::Construct(const FArguments& InArgs)
{
	using namespace VernalisHUDStyle;

	FocusedPlant = InArgs._FocusedPlant;

	PanelBrush = FSlateColorBrush(FLinearColor(0.03f, 0.04f, 0.03f, 0.78f));
	DotBrush = FSlateColorBrush(FLinearColor(1.f, 1.f, 1.f, 0.75f));
	RuleBrush = FSlateColorBrush(Moss);

	ChildSlot
	[
		SNew(SOverlay)

		// Crosshair dot
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(4.f).HeightOverride(4.f)
			[
				SNew(SBorder).BorderImage(&DotBrush)
			]
		]

		// Plant prompt, just below the crosshair
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.Padding(0.f, 90.f, 0.f, 0.f)
		[
			SNew(STextBlock)
			.Text(this, &SVernalisHUD::GetPromptText)
			.Visibility(this, &SVernalisHUD::GetPromptVisibility)
			.Font(Font(15, TEXT("Regular"), 40))
			.ColorAndOpacity(Ink)
			.ShadowOffset(FVector2D(1.f, 1.f))
			.ShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.6f))
		]

		// Discovery card, top centre
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Top)
		.Padding(0.f, 64.f, 0.f, 0.f)
		[
			SNew(SVerticalBox)
			.Visibility_Lambda([this]() { return DiscoveryTimeLeft > 0.f ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })

			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("NewSpecies", "NEW SPECIES RECORDED"))
				.Font(Font(11, TEXT("Regular"), 300))
				.ColorAndOpacity_Lambda([this]() { return FSlateColor(GetDiscoveryColour() * Moss); })
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0.f, 8.f, 0.f, 0.f)
			[
				SAssignNew(DiscoveryTitle, STextBlock)
				.Font(Font(30, TEXT("Light")))
				.ColorAndOpacity_Lambda([this]() { return FSlateColor(GetDiscoveryColour() * Ink); })
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(0.f, 2.f, 0.f, 0.f)
			[
				SAssignNew(DiscoveryLatin, STextBlock)
				.Font(Font(14, TEXT("Italic")))
				.ColorAndOpacity_Lambda([this]() { return FSlateColor(GetDiscoveryColour() * InkQuiet); })
			]
		]

		// Herbarium panel, right side
		+ SOverlay::Slot()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Fill)
		[
			SNew(SBox)
			.WidthOverride(520.f)
			.Visibility_Lambda([this]() { return bHerbariumOpen ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed; })
			[
				SNew(SBorder)
				.BorderImage(&PanelBrush)
				.Padding(FMargin(40.f, 48.f))
				[
					SNew(SVerticalBox)

					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(STextBlock)
						.Text(LOCTEXT("Herbarium", "HERBARIUM"))
						.Font(Font(22, TEXT("Bold"), 240))
						.ColorAndOpacity(Ink)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0.f, 10.f, 0.f, 0.f)
					[
						SAssignNew(HerbariumCount, STextBlock)
						.Font(Font(12))
						.ColorAndOpacity(InkQuiet)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0.f, 14.f, 0.f, 18.f)
					[
						SNew(SBox).WidthOverride(56.f).HeightOverride(2.f).HAlign(HAlign_Left)
						[
							SNew(SBorder).BorderImage(&RuleBrush)
						]
					]
					+ SVerticalBox::Slot().FillHeight(1.f)
					[
						SAssignNew(HerbariumList, SScrollBox)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0.f, 16.f, 0.f, 0.f)
					[
						SNew(STextBlock)
						.Text(LOCTEXT("CloseHint", "Tab  close"))
						.Font(Font(11, TEXT("Regular"), 60))
						.ColorAndOpacity(InkQuiet)
					]
				]
			]
		]
	];

	SetHerbarium({});
}

void SVernalisHUD::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	DiscoveryTimeLeft = FMath::Max(0.f, DiscoveryTimeLeft - InDeltaTime);
}

FLinearColor SVernalisHUD::GetDiscoveryColour() const
{
	// Fade in over 0.4 s, hold, fade out over the last second.
	const float Elapsed = VernalisHUDStyle::DiscoverySeconds - DiscoveryTimeLeft;
	const float Alpha = FMath::Min(FMath::Clamp(Elapsed / 0.4f, 0.f, 1.f), FMath::Clamp(DiscoveryTimeLeft, 0.f, 1.f));
	return FLinearColor(1.f, 1.f, 1.f, Alpha);
}

FText SVernalisHUD::GetPromptText() const
{
	const AVernalisPlant* Plant = FocusedPlant.Get();
	if (!Plant)
	{
		return FText::GetEmpty();
	}

	const UVernalisPlantSpecies* Species = Plant->GetSpecies();
	const FText Name = Species ? Species->CommonName : LOCTEXT("Unknown", "Unknown plant");

	if (Plant->IsDormant())
	{
		return FText::Format(LOCTEXT("PromptWake", "E   Wake  {0}"), Name);
	}
	if (Plant->IsFullyGrown())
	{
		return Name;
	}
	return FText::Format(LOCTEXT("PromptTend", "E   Tend  {0}"), Name);
}

EVisibility SVernalisHUD::GetPromptVisibility() const
{
	return FocusedPlant.Get() ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
}

void SVernalisHUD::ShowDiscovery(const UVernalisPlantSpecies* Species)
{
	if (!Species)
	{
		return;
	}
	DiscoveryTitle->SetText(Species->CommonName);
	DiscoveryLatin->SetText(Species->LatinName);
	DiscoveryTimeLeft = VernalisHUDStyle::DiscoverySeconds;
}

void SVernalisHUD::ToggleHerbarium()
{
	bHerbariumOpen = !bHerbariumOpen;
}

void SVernalisHUD::SetHerbarium(const TArray<TObjectPtr<UVernalisPlantSpecies>>& Recorded)
{
	HerbariumList->ClearChildren();

	if (Recorded.IsEmpty())
	{
		HerbariumList->AddSlot()
		[
			SNew(STextBlock)
			.Text(LOCTEXT("Empty", "No plants recorded yet. Find something sleeping and wake it."))
			.Font(VernalisHUDStyle::Font(13, TEXT("Italic")))
			.ColorAndOpacity(VernalisHUDStyle::InkQuiet)
			.AutoWrapText(true)
		];
	}

	for (const UVernalisPlantSpecies* Species : Recorded)
	{
		if (Species)
		{
			HerbariumList->AddSlot().Padding(0.f, 0.f, 0.f, 26.f)
			[
				MakeHerbariumEntry(Species)
			];
		}
	}

	HerbariumCount->SetText(FText::Format(LOCTEXT("Count", "{0} {0}|plural(one=species,other=species) recorded"), Recorded.Num()));
}

TSharedRef<SWidget> SVernalisHUD::MakeHerbariumEntry(const UVernalisPlantSpecies* Species) const
{
	using namespace VernalisHUDStyle;

	FText Needs = FText::Format(
		LOCTEXT("Needs", "Wakes in {0} - {1} - {2} - {3}"),
		UEnum::GetDisplayValueAsText(Species->WakeSeason),
		UEnum::GetDisplayValueAsText(Species->Light),
		UEnum::GetDisplayValueAsText(Species->Moisture),
		Species->Soil);
	if (Species->bNeedsColdPeriod)
	{
		Needs = FText::Format(LOCTEXT("NeedsCold", "{0} - needs a winter frost"), Needs);
	}

	return SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(STextBlock).Text(Species->CommonName).Font(Font(19, TEXT("Regular"))).ColorAndOpacity(Ink)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0.f, 2.f, 0.f, 0.f)
		[
			SNew(STextBlock)
			.Text(FText::Format(LOCTEXT("Names", "{0} - {1}"), Species->LatinName, Species->DanishName))
			.Font(Font(12, TEXT("Italic")))
			.ColorAndOpacity(Moss)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0.f, 8.f, 0.f, 0.f)
		[
			SNew(STextBlock).Text(Needs).Font(Font(11)).ColorAndOpacity(InkQuiet).AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0.f, 8.f, 0.f, 0.f)
		[
			SNew(STextBlock).Text(Species->Lore).Font(Font(13, TEXT("Italic"))).ColorAndOpacity(Ink).AutoWrapText(true)
		];
}

#undef LOCTEXT_NAMESPACE
