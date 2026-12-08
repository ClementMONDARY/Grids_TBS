#include "OccupiableCell_Base.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Grid_Base.h"
#include "UObject/ConstructorHelpers.h"

AOccupiableCell_Base::AOccupiableCell_Base()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, -5.f));
	Mesh->SetRelativeScale3D(FVector(0.95f, 0.95f, 0.1f));
}

#if WITH_EDITOR
void AOccupiableCell_Base::PostEditMove(const bool bFinished)
{
	Super::PostEditMove(bFinished);
	if (bFinished)
	{
		AGrid_Base::SnapToGrid(*this);
	}
}
#endif
