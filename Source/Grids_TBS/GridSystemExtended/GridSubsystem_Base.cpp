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
	
	PlayerEntities.Empty();
	PossessedPlayer = nullptr;
	for (AGridEntity_Base* Entity : TActorRange<AGridEntity_Base>(&InWorld))
	{
		if (APlayerEntity* Player = Cast<APlayerEntity>(Entity))
		{
			PlayerEntities.Add(Player);
		}
	}
	UE_LOG(LogTemp, Log, TEXT("GridSubsystem: initialized %d players on board."), PlayerEntities.Num())
	
	if (!PlayerEntities.IsEmpty()) { PossessedPlayer = PlayerEntities[0]; }
	UE_LOG(LogTemp, Log, TEXT("GridSubsystem: currently possessed player : %s."), *PossessedPlayer->GetActorNameOrLabel());

	UE_LOG(LogTemp, Log, TEXT("GridSubsystem: initialized grid with %d cells."), Cells.Num())
	DebugGrid(InWorld);
	SetCellsOccupancy(InWorld);
}

void UGridSubsystem_Base::SetCellsOccupancy(UWorld& InWorld)
{
	for (AGridEntity_Base* Entity: TActorRange<AGridEntity_Base>(&InWorld))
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
	
	FlushPersistentDebugLines(World);
	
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

bool UGridSubsystem_Base::TryMoveEntity(AGridEntity_Base* Entity, FVector2D Direction)
{
	if (!Entity || Entity->IsMoving() || !PossessedPlayer) { return false; }
	
	const FIntPoint FromCoords = GetEntityCell(Entity);
	const FIntPoint Offset(FMath::RoundToInt32(Direction.Y), FMath::RoundToInt32(Direction.X));
	if (Offset == FIntPoint::ZeroValue || (Offset.X != 0 && Offset.Y != 0))	{ return false;	}
	
	const FIntPoint ToCoords = FromCoords + Offset;
	
	FGridCell_Base* FromCell = Cells.Find(FromCoords);
	FGridCell_Base* ToCell   = Cells.Find(ToCoords);
	if (!FromCell || !ToCell || !ToCell->IsEmpty()) { return false;}
	
	FromCell->Occupant = nullptr;
	ToCell->Occupant = Entity;
	DebugGrid(*GetWorld());
	Entity->BeginMove(ToCoords);
	return true;
}

bool UGridSubsystem_Base::TrySwapPlayer()
{
	if (!PossessedPlayer) { return false;}
	
	const int32 FoundIndex = PlayerEntities.IndexOfByKey(PossessedPlayer);
	if (FoundIndex == INDEX_NONE || PlayerEntities.IsEmpty()) { return false; }
	
	const int32 NextIndex = (FoundIndex + 1) % PlayerEntities.Num();
	APlayerEntity* NextPlayer = PlayerEntities[NextIndex];
	if (NextPlayer == PossessedPlayer) { return false; }
	
	PossessedPlayer = NextPlayer;
	UE_LOG(LogTemp, Log, TEXT("GridSubsystem: newly possessed player : %s."), *PossessedPlayer->GetActorNameOrLabel());
	return true;
}
