// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GridBehavior.h"
#include "MoveBehavior.generated.h"

class AGridEntity_Base;
class UGridSubsystem_Base;

/**
 * 
 */
UCLASS()
class GRIDS_TBS_API UMoveBehavior : public UGridBehavior
{
	GENERATED_BODY()

public:
	virtual bool TryMove(AGridEntity_Base& Owner, UGridSubsystem_Base& Grid, FIntPoint Dir) const override;
};
