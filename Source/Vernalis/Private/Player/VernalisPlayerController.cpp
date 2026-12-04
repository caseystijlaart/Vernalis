#include "Player/VernalisPlayerController.h"

#include "Player/VernalisCharacter.h"
#include "Player/VernalisHerbariumSubsystem.h"
#include "UI/SVernalisHUD.h"
#include "World/VernalisSpreadSubsystem.h"

#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "EngineUtils.h"
#include "Widgets/SWeakWidget.h"

void AVernalisPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;

	// Start with a small island of colour around the garden.
	if (UVernalisSpreadSubsystem* Spread = GetWorld()->GetSubsystem<UVernalisSpreadSubsystem>())
	{
		for (TActorIterator<AActor> It(GetWorld()); It; ++It)
		{
			if (It->ActorHasTag(TEXT("VernalisSpreadOrigin")))
			{
				Spread->SetCenter(It->GetActorLocation());
				break;
			}
		}
		Spread->SetRadius(StartingLifeRadius, true);
	}

	TWeakObjectPtr<AVernalisPlayerController> WeakThis(this);
	HUDWidget = SNew(SVernalisHUD)
		.FocusedPlant_Lambda([WeakThis]() -> AVernalisPlant*
		{
			if (const AVernalisPlayerController* PC = WeakThis.Get())
			{
				if (const AVernalisCharacter* Character = Cast<AVernalisCharacter>(PC->GetPawn()))
				{
					return Character->GetFocusedPlant();
				}
			}
			return nullptr;
		});

	if (GEngine && GEngine->GameViewport)
	{
		ViewportWrapper = SNew(SWeakWidget).PossiblyNullContent(HUDWidget);
		GEngine->GameViewport->AddViewportWidgetContent(ViewportWrapper.ToSharedRef(), 10);
	}

	if (UVernalisHerbariumSubsystem* Herbarium = GetGameInstance()->GetSubsystem<UVernalisHerbariumSubsystem>())
	{
		RecordedHandle = Herbarium->OnSpeciesRecorded.AddUObject(this, &AVernalisPlayerController::HandleSpeciesRecorded);
		HUDWidget->SetHerbarium(Herbarium->GetRecorded());
	}
}

void AVernalisPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UVernalisHerbariumSubsystem* Herbarium = GI->GetSubsystem<UVernalisHerbariumSubsystem>())
		{
			Herbarium->OnSpeciesRecorded.Remove(RecordedHandle);
		}
	}

	if (GEngine && GEngine->GameViewport && ViewportWrapper.IsValid())
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(ViewportWrapper.ToSharedRef());
	}
	ViewportWrapper.Reset();
	HUDWidget.Reset();

	Super::EndPlay(EndPlayReason);
}

void AVernalisPlayerController::ToggleHerbarium()
{
	if (HUDWidget.IsValid())
	{
		HUDWidget->ToggleHerbarium();
	}
}

void AVernalisPlayerController::HandleSpeciesRecorded(UVernalisPlantSpecies* Species)
{
	if (!HUDWidget.IsValid())
	{
		return;
	}

	HUDWidget->ShowDiscovery(Species);
	if (const UVernalisHerbariumSubsystem* Herbarium = GetGameInstance()->GetSubsystem<UVernalisHerbariumSubsystem>())
	{
		HUDWidget->SetHerbarium(Herbarium->GetRecorded());
	}
}
