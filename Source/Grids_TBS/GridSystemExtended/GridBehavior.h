// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GridBehavior.generated.h"

class AGridEntity_Base;
class UGridSubsystem_Base;

/**
 * 
 */
UCLASS(Abstract, EditInlineNew, DefaultToInstanced, CollapseCategories)
class GRIDS_TBS_API UGridBehavior : public UObject
{
	GENERATED_BODY()
	
public:
	virtual bool TryMove(AGridEntity_Base& Owner, UGridSubsystem_Base& Grid, FIntPoint Dir) const;
};
