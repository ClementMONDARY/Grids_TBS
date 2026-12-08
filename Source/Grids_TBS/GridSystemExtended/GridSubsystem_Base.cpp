#include "GridSubsystem_Base.h"

#include "EngineUtils.h"
#include "Grid_Base.h"
#include "GridEntity_Base.h"
#include "DrawDebugHelpers.h"
#include "OccupiableCell_Base.h"

bool UGridSubsystem_Base::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	// No subsystem in editor
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UGridSubsystem_Base::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	Cells.Empty();
	
	for (const AOccupiableCell_Base* OccupiableCell : TActorRange<AOccupiableCell_Base>(&InWorld))
	{
		FIntPoint Coords = AGrid_Base::FindInWorld(&InWorld)->WorldToCell(OccupiableCell->GetActorLocation());
		Cells.Emplace(Coords, FGridCell_Base(Coords));
	}

	UE_LOG(LogTemp, Log, TEXT("GridSubsystem: initialized grid with %d cells."), Cells.Num())
	UpdateGrid();
}

void UGridSubsystem_Base::SetCellsOccupancy(UWorld& InWorld)
{
	for (auto* Entity: TActorRange<AGridEntity_Base>(&InWorld))
	{
		FIntPoint Coords = AGrid_Base::FindInWorld(&InWorld)->WorldToCell(Entity->GetActorLocation());
		if (FGridCell_Base* Cell = Cells.Find(Coords); Cell && Cell->IsEmpty())
		{
			
			Cell->Occupant = Entity;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Cell @ %s doesn't exist or is already assigned"), *Coords.ToString());
		}
	}
}

void UGridSubsystem_Base::DebugGrid(UWorld& InWorld) const
{
	UWorld* World = GetWorld();
	AGrid_Base* Grid = AGrid_Base::FindInWorld(World);
	
	for (auto& Pair : Cells)
	{
		FIntPoint Coords = Pair.Key;
		FGridCell_Base Cell = Pair.Value;
		FVector WorldLocation = AGrid_Base::FindInWorld(&InWorld)->CellToWorld(Coords);
		FVector Extents = FVector(95.f, 95.f, 10.f) / 2;
		FColor BoxColor = Cell.IsEmpty() ? FColor::Green : FColor::Red;
		
		if (!Cell.IsEmpty())
		{
			UE_LOG(LogTemp, Log, TEXT("Cell %s is occupied"), *Coords.ToString());
		}
		DrawDebugBox(&InWorld, WorldLocation, Extents, BoxColor, true);
		DrawDebugString(&InWorld, WorldLocation, *Coords.ToString());
		
	}
}

FIntPoint UGridSubsystem_Base::GetEntityCell(AGridEntity_Base* Entity) const
{
	return AGrid_Base::FindInWorld(GetWorld())->WorldToCell(Entity->GetActorLocation());
}

void UGridSubsystem_Base::UpdateGrid()
{
	UWorld* World = GetWorld();
	SetCellsOccupancy(*World);
	DebugGrid(*World);
}

bool UGridSubsystem_Base::TryMoveEntity(AGridEntity_Base* Entity, FVector2D Direction)
{
	UWorld* World = GetWorld();
	AGrid_Base* Grid = AGrid_Base::FindInWorld(World);
	
	if (FGridCell_Base* Cell = GetEntityCell(Entity); Cell && Cell->IsEmpty())
	{
		UpdateGrid();
		Entity->BeginMove()
		return true;
	}
	else
	{
		return false;
	}
}
