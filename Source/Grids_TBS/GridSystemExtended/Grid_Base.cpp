#include "Grid_Base.h"
#include "Camera/CameraComponent.h"
#include "EngineUtils.h"

AGrid_Base::AGrid_Base()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Root);
}

void AGrid_Base::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Top down camera above the center of the grid. Screen-up = world +X, screen-right = world +Y.
	const FVector Center(Dimensions.X * CellSize * 0.5f, Dimensions.Y * CellSize * 0.5f, 0.f);
	const float Height = FMath::Max(Dimensions.X, Dimensions.Y) * CellSize * 0.8f;
	Camera->SetRelativeLocationAndRotation(Center + FVector(0.f, 0.f, Height), FRotator(-90.f, 0.f, 0.f));
}

FVector AGrid_Base::CellToWorld(const FIntPoint Cell) const
{
	return GetActorLocation() + FVector((Cell.X + 0.5) * CellSize, (Cell.Y + 0.5) * CellSize, 0.0);
}

FIntPoint AGrid_Base::WorldToCell(const FVector& WorldLocation) const
{
	const FVector Local = WorldLocation - GetActorLocation();
	return FIntPoint(FMath::FloorToInt32(Local.X / CellSize), FMath::FloorToInt32(Local.Y / CellSize));
}

AGrid_Base* AGrid_Base::FindInWorld(UWorld* World)
{
	if (!World)
	{
		return nullptr;
	}
	for (AGrid_Base* Grid : TActorRange<AGrid_Base>(World))
	{
		return Grid; // First one.
	}
	return nullptr;
}

#if WITH_EDITOR
void AGrid_Base::SnapToGrid(AActor& Actor)
{
	const AGrid_Base* Grid = FindInWorld(Actor.GetWorld());
	if (!Grid)
	{
		return;
	}

	const FVector Current = Actor.GetActorLocation();
	FVector Snapped = Grid->CellToWorld(Grid->WorldToCell(Current));
	Snapped.Z = Current.Z;

	if (!Snapped.Equals(Current))
	{
		Actor.Modify(); // Records the change for the editor's Undo.
		Actor.SetActorLocation(Snapped);
	}
}
#endif
