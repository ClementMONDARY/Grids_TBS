#include "GridSubsystem_Base.h"

#include "EngineUtils.h"
#include "Grid_Base.h"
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

	UE_LOG(LogTemp, Log, TEXT("GridSubsystem: initialized grid with %d cells."), Cells.Num());
}