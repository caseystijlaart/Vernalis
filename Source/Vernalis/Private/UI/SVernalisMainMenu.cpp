#include "UI/SVernalisMainMenu.h"

#include "Brushes/SlateColorBrush.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "VernalisMainMenu"

namespace VernalisMenuStyle
{
	// Warm off-white for text, a muted moss tone for accents.
	const FLinearColor Ink(0.96f, 0.94f, 0.88f, 1.0f);
	const FLinearColor InkQuiet(0.96f, 0.94f, 0.88f, 0.55f);
	const FLinearColor Moss(0.55f, 0.68f, 0.38f, 1.0f);

	FSlateFontInfo Font(const int32 Size, const FName Typeface = TEXT("Regular"), const int32 LetterSpacing = 0)
	{
		FSlateFontInfo Info = FCoreStyle::GetDefaultFontStyle(Typeface, Size);
		Info.LetterSpacing = LetterSpacing;
		return Info;
	}
}

void SVernalisMainMenu::Construct(const FArguments& InArgs)
{
	using namespace VernalisMenuStyle;

	OnBegin = InArgs._OnBegin;
	OnQuit = InArgs._OnQuit;

	// Transparent text buttons; hover shows a faint moss wash.
	ButtonStyle = FButtonStyle()
		.SetNormal(FSlateColorBrush(FLinearColor::Transparent))
		.SetHovered(FSlateColorBrush(FLinearColor(Moss.R, Moss.G, Moss.B, 0.18f)))
		.SetPressed(FSlateColorBrush(FLinearColor(Moss.R, Moss.G, Moss.B, 0.30f)))
		.SetDisabled(FSlateColorBrush(FLinearColor::Transparent))
		.SetNormalPadding(FMargin(12.f, 6.f))
		.SetPressedPadding(FMargin(12.f, 7.f, 12.f, 5.f));

	// Dark wash behind the left column so text stays readable over a bright sky.
	ShadeBrush = FSlateColorBrush(FLinearColor(0.02f, 0.03f, 0.02f, 0.42f));
	RuleBrush = FSlateColorBrush(Moss);

	ChildSlot
	[
		SNew(SOverlay)

		+ SOverlay::Slot()
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Fill)
		[
			SNew(SBox)
			.WidthOverride(620.f)
			[
				SNew(SBorder)
				.BorderImage(&ShadeBrush)
				.Padding(FMargin(96.f, 0.f, 48.f, 0.f))
				.VAlign(VAlign_Center)
				[
					SNew(SVerticalBox)

					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						SNew(STextBlock)
						.Text(LOCTEXT("Title", "VERNALIS"))
						.Font(Font(64, TEXT("Bold"), 280))
						.ColorAndOpacity(Ink)
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(4.f, 14.f, 0.f, 0.f)
					[
						SNew(SBox)
						.WidthOverride(72.f)
						.HeightOverride(2.f)
						.HAlign(HAlign_Left)
						[
							SNew(SBorder).BorderImage(&RuleBrush)
						]
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(4.f, 14.f, 0.f, 56.f)
					[
						SNew(STextBlock)
						.Text(LOCTEXT("Tagline", "What the frost kept, the spring returns."))
						.Font(Font(16, TEXT("Italic")))
						.ColorAndOpacity(InkQuiet)
					]

					+ SVerticalBox::Slot().AutoHeight()
					[ MakeMenuButton(LOCTEXT("Begin", "Begin"), OnBegin, true) ]

					+ SVerticalBox::Slot().AutoHeight()
					[ MakeMenuButton(LOCTEXT("Continue", "Continue"), FOnVernalisMenuAction(), false) ]

					+ SVerticalBox::Slot().AutoHeight()
					[ MakeMenuButton(LOCTEXT("Settings", "Settings"), FOnVernalisMenuAction(), false) ]

					+ SVerticalBox::Slot().AutoHeight()
					[ MakeMenuButton(LOCTEXT("Quit", "Quit"), OnQuit, true) ]
				]
			]
		]

		+ SOverlay::Slot()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Bottom)
		.Padding(0.f, 0.f, 40.f, 32.f)
		[
			SNew(STextBlock)
			.Text(LOCTEXT("Build", "Prototype 0.1"))
			.Font(Font(11))
			.ColorAndOpacity(InkQuiet)
		]
	];
}

TSharedRef<SWidget> SVernalisMainMenu::MakeMenuButton(const FText& Label, FOnVernalisMenuAction Action, const bool bEnabled)
{
	using namespace VernalisMenuStyle;

	return SNew(SBox)
		.HAlign(HAlign_Left)
		.Padding(FMargin(-12.f, 2.f, 0.f, 2.f))
		[
			SNew(SButton)
			.ButtonStyle(&ButtonStyle)
			.IsEnabled(bEnabled)
			.OnClicked_Lambda([Action]()
			{
				Action.ExecuteIfBound();
				return FReply::Handled();
			})
			[
				SNew(STextBlock)
				.Text(Label)
				.Font(Font(22, TEXT("Light"), 60))
				.ColorAndOpacity(bEnabled ? Ink : InkQuiet)
			]
		];
}

#undef LOCTEXT_NAMESPACE
