#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GridTypes_Base.h"
#include "GridSubsystem_Base.generated.h"

UCLASS()
class GRIDSBASE_API UGridSubsystem_Base : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
	
private:
	UPROPERTY()
	TMap<FIntPoint, FGridCell_Base> Cells;

	void SetCellsOccupancy(UWorld& InWorld);	
	void DebugGrid(UWorld& InWorld) const;
};
