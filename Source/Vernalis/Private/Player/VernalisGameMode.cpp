#include "Player/VernalisGameMode.h"

#include "Player/VernalisCharacter.h"
#include "Player/VernalisPlayerController.h"

AVernalisGameMode::AVernalisGameMode()
{
	DefaultPawnClass = AVernalisCharacter::StaticClass();
	PlayerControllerClass = AVernalisPlayerController::StaticClass();
}
