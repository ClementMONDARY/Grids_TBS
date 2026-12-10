// Fill out your copyright notice in the Description page of Project Settings.
#include "MoveBehavior.h"
#include "CoreMinimal.h"
#include "GridSubsystem_Base.h"
#include "GridEntity_Base.h"

bool UMoveBehavior::TryMove(AGridEntity_Base& Owner, UGridSubsystem_Base& Grid, FIntPoint Dir) const
{
	return Super::TryMove(Owner, Grid, Dir);
}
