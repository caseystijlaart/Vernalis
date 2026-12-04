#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VernalisMenuGameMode.generated.h"

/** Game mode for the start screen level: no pawn, menu controller only. */
UCLASS()
class VERNALIS_API AVernalisMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVernalisMenuGameMode();
};
