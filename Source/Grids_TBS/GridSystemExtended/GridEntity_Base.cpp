#include "GridEntity_Base.h"

#include "GridSubsystem_Base.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Grid_Base.h"
#include "UObject/ConstructorHelpers.h"

AGridEntity_Base::AGridEntity_Base()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	// Placeholder :
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, 40.f));
	Mesh->SetRelativeScale3D(FVector(0.8f));
}

#if WITH_EDITOR
void AGridEntity_Base::PostEditMove(const bool bFinished)
{
	Super::PostEditMove(bFinished);
	if (bFinished)
	{
		AGrid_Base::SnapToGrid(*this);
	}
}
#endif

void AGridEntity_Base::BeginMove(FIntPoint Target)
{
	if (bIsMoving) { return; }
	
	MoveStartLocation = GetActorLocation();
	MoveTargetLocation = AGrid_Base::FindInWorld(GetWorld())->CellToWorld(Target);
	bIsMoving = true;
	MoveAlpha = 0.f;
	SetActorTickEnabled(true);
}

void AGridEntity_Base::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bIsMoving)
	{
		MoveAlpha += DeltaTime / FMath::Max(MoveDuration, KINDA_SMALL_NUMBER);

		if (MoveAlpha >= 1.f)
		{
			SetActorLocation(MoveTargetLocation);
			CompleteMove();
		}
		else
		{
			SetActorLocation(FMath::Lerp(MoveStartLocation, MoveTargetLocation, MoveAlpha));
		}
	}
}

void AGridEntity_Base::CompleteMove()
{
	bIsMoving = false;
	SetActorTickEnabled(false);
}