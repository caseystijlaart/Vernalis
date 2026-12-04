#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VernalisGameMode.generated.h"

/** Game mode for playable levels: first-person linewalker and gameplay HUD. */
UCLASS()
class VERNALIS_API AVernalisGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVernalisGameMode();
};
