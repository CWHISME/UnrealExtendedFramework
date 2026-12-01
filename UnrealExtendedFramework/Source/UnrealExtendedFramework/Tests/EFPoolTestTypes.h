// Copyright Moon Punch Games. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "FXSystemComponent.h"
#include "GameFramework/Actor.h"
#include "Systems/Pool/EFPoolableInterface.h"
#include "EFPoolTestTypes.generated.h"

/** Counts pool callbacks, for the object pool tests. Not for use in games. */
UCLASS(NotBlueprintable, NotPlaceable, HideDropdown)
class AEFPoolTestActor : public AActor, public IEFPoolable
{
	GENERATED_BODY()

public:
	AEFPoolTestActor()
	{
		RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
		PrimaryActorTick.bCanEverTick = true;
		PrimaryActorTick.bStartWithTickEnabled = true;
	}

	virtual void OnAcquiredFromPool_Implementation() override { ++Acquires; }
	virtual void OnReleasedToPool_Implementation() override { ++Releases; }

	int32 Acquires = 0;
	int32 Releases = 0;
};

/** A bare engine FX component for the park tests: no asset, no Niagara dependency. Not for use in games. */
UCLASS(NotBlueprintable, NotPlaceable, HideDropdown)
class UEFPoolTestFxComponent : public UFXSystemComponent
{
	GENERATED_BODY()
};

/** An actor with an auto-activating effect (UEFPoolTestFxComponent), for the park tests. Not for use in games. */
UCLASS(NotBlueprintable, NotPlaceable, HideDropdown)
class AEFPoolTestEffectActor : public AActor
{
	GENERATED_BODY()

public:
	AEFPoolTestEffectActor()
	{
		Effect = CreateDefaultSubobject<UEFPoolTestFxComponent>(TEXT("Effect"));
		Effect->bAutoActivate = true;
		RootComponent = Effect;
	}

	UPROPERTY()
	TObjectPtr<UEFPoolTestFxComponent> Effect;
};
