#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GridTypes_Base.h"
#include "PlayerEntity.h"
#include "GridSubsystem_Base.generated.h"

UCLASS()
class GRIDS_TBS_API UGridSubsystem_Base : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	bool TryMoveEntity(AGridEntity_Base* Entity, FVector2D Direction);
	void UpdateGrid();
	
	UPROPERTY()
	TArray<TObjectPtr<APlayerEntity>> PlayerEntities;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
	FIntPoint GetEntityCell(AGridEntity_Base* Entity) const;
	
private:
	UPROPERTY()
	TMap<FIntPoint, FGridCell_Base> Cells;
	
	void SetCellsOccupancy(UWorld& InWorld);
	void DebugGrid(UWorld& InWorld) const;
};
