#pragma once

#include "CoreMinimal.h"
#include "GridTypes_Base.generated.h"

class AGridEntity_Base;

USTRUCT()
struct GRIDSBASE_API FGridCell_Base
{
	GENERATED_BODY()
	
	FGridCell_Base() = default;
	FGridCell_Base(FIntPoint InCoords) : Coords(InCoords), X(Coords.X), Y(Coords.Y) {};
	
	bool IsEmpty() const {
		return Occupant == nullptr;
	}
	
	UPROPERTY()
	FIntPoint Coords;
	
	UPROPERTY()
	int32 X = 0;
	
	UPROPERTY()
	int32 Y = 0;
	
	UPROPERTY()
	TObjectPtr<AGridEntity_Base> Occupant = nullptr;
};
