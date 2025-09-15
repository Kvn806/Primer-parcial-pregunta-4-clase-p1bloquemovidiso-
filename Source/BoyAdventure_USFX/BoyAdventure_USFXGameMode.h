// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BoyAdventure_USFXGameMode.generated.h"

UCLASS(minimalapi)
class ABoyAdventure_USFXGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABoyAdventure_USFXGameMode();

protected:
	virtual void BeginPlay() override;
};
