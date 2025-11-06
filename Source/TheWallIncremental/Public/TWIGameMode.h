#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TWIGameMode.generated.h"

/**
 * Custom Game Mode class for "The Wall Incremental" game project.
 *
 * ATWIGameMode is derived from AGameModeBase and is customized to define the behavior and rules of the game.
 * It specifies a custom PlayerController class (ATWIPlayerController) and sets the DefaultPawnClass to null,
 * aligning with the mechanics of this game mode where no controllable pawn is used.
 */
UCLASS()
class THEWALLINCREMENTAL_API ATWIGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATWIGameMode();
};
