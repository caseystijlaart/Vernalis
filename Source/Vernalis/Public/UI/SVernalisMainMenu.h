#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Styling/SlateTypes.h"

DECLARE_DELEGATE(FOnVernalisMenuAction);

/**
 * Code-only start screen (no UMG assets needed).
 * Left-aligned title, tagline and a short list of text buttons over the live 3D scene.
 */
class VERNALIS_API SVernalisMainMenu : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SVernalisMainMenu) {}
		SLATE_EVENT(FOnVernalisMenuAction, OnBegin)
		SLATE_EVENT(FOnVernalisMenuAction, OnQuit)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	virtual bool SupportsKeyboardFocus() const override { return true; }

private:
	TSharedRef<SWidget> MakeMenuButton(const FText& Label, FOnVernalisMenuAction Action, bool bEnabled);

	FOnVernalisMenuAction OnBegin;
	FOnVernalisMenuAction OnQuit;

	FButtonStyle ButtonStyle;
	FSlateBrush ShadeBrush;
	FSlateBrush RuleBrush;
};
