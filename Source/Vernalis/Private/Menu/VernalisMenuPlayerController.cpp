#include "Menu/VernalisMenuPlayerController.h"

#include "Vernalis.h"
#include "UI/SVernalisMainMenu.h"
#include "World/VernalisSpreadSubsystem.h"

#include "Camera/CameraActor.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/PackageName.h"
#include "Widgets/SWeakWidget.h"

namespace
{
	const FName MenuCameraTag(TEXT("VernalisMenuCamera"));
	const FName SpreadOriginTag(TEXT("VernalisSpreadOrigin"));
}

AVernalisMenuPlayerController::AVernalisMenuPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
	bShowMouseCursor = true;
}

void AVernalisMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	UVernalisSpreadSubsystem* Spread = GetWorld()->GetSubsystem<UVernalisSpreadSubsystem>();

	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(MenuCameraTag))
		{
			MenuCamera = *It;
		}
		if (Spread && It->ActorHasTag(SpreadOriginTag))
		{
			Spread->SetCenter(It->GetActorLocation());
		}
	}

	if (MenuCamera.IsValid())
	{
		SetViewTarget(MenuCamera.Get());
	}
	else
	{
		UE_LOG(LogVernalis, Warning, TEXT("No actor tagged '%s' found; menu uses the default view."), *MenuCameraTag.ToString());
	}

	if (Spread)
	{
		Spread->SetRadius(0.f, true);
	}

	MenuWidget = SNew(SVernalisMainMenu)
		.OnBegin(FOnVernalisMenuAction::CreateUObject(this, &AVernalisMenuPlayerController::HandleBegin))
		.OnQuit(FOnVernalisMenuAction::CreateUObject(this, &AVernalisMenuPlayerController::HandleQuit));

	if (GEngine && GEngine->GameViewport)
	{
		ViewportWrapper = SNew(SWeakWidget).PossiblyNullContent(MenuWidget);
		GEngine->GameViewport->AddViewportWidgetContent(ViewportWrapper.ToSharedRef());

		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(MenuWidget);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(InputMode);
	}
}

void AVernalisMenuPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GEngine && GEngine->GameViewport && ViewportWrapper.IsValid())
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(ViewportWrapper.ToSharedRef());
	}
	ViewportWrapper.Reset();
	MenuWidget.Reset();

	Super::EndPlay(EndPlayReason);
}

void AVernalisMenuPlayerController::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Elapsed += DeltaSeconds;

	// Slow, eased spread through the garden so the front is visible,
	// then the colour races out to the horizon.
	if (UVernalisSpreadSubsystem* Spread = GetWorld()->GetSubsystem<UVernalisSpreadSubsystem>())
	{
		const float Alpha = FMath::Clamp((Elapsed - 1.f) / ColourReturnSeconds, 0.f, 1.f);
		const float Eased = FMath::InterpEaseInOut(0.f, 1.f, Alpha, 2.f);
		const float Racing = FMath::Max(0.f, Elapsed - 1.f - ColourReturnSeconds) * HorizonSpeed;
		Spread->SetRadius(Eased * GardenRadius + Racing, true);
	}

	// Slow drift keeps the scene alive behind the menu.
	if (AActor* Camera = MenuCamera.Get())
	{
		Camera->AddActorWorldOffset(Camera->GetActorRightVector() * CameraDriftSpeed * DeltaSeconds);
	}
}

void AVernalisMenuPlayerController::HandleBegin()
{
	const FString PackagePath = FString::Printf(TEXT("/Game/Vernalis/Maps/%s"), *FirstLevelName.ToString());
	if (!FPackageName::DoesPackageExist(PackagePath))
	{
		UE_LOG(LogVernalis, Warning, TEXT("'%s' does not exist yet. Build the first playable level before using Begin."), *PackagePath);
		return;
	}

	UGameplayStatics::OpenLevel(this, FName(*PackagePath));
}

void AVernalisMenuPlayerController::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
}
