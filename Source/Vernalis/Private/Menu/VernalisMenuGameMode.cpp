#include "Menu/VernalisMenuGameMode.h"

#include "Menu/VernalisMenuPlayerController.h"

AVernalisMenuGameMode::AVernalisMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AVernalisMenuPlayerController::StaticClass();
}
