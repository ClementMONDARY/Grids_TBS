// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerEntity.h"

#include "GridSubsystem_Base.h"
#include "Grid_Base.h"


// Sets default values
APlayerEntity::APlayerEntity()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bIsPlayer = true;
}

// Called when the game starts or when spawned
void APlayerEntity::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APlayerEntity::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bIsMoving)
	{
		MoveAlpha += DeltaTime / FMath::Max(0.5f, KINDA_SMALL_NUMBER);

		if (MoveAlpha >= 1.f)
		{
			SetActorLocation(TargetPosition);
			CompleteMove();
		}
		else
		{
			SetActorLocation(FMath::Lerp(MoveStartLocation, MoveTargetLocation, MoveAlpha));
		}
	}
}

void APlayerEntity::CompleteMove()
{
	bIsMoving = false;
	SetActorTickEnabled(false);
	UGridSubsystem_Base::UpdateGrid();
}

