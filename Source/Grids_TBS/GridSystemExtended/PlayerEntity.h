// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "CoreMinimal.h"
#include "GridEntity_Base.h"

#include "PlayerEntity.generated.h"

UCLASS()
class GRIDS_TBS_API APlayerEntity : public AGridEntity_Base
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APlayerEntity();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void CompleteMove();
	
private:
	float MoveAlpha = 0.f;
	FVector MoveStartLocation;
	FVector MoveTargetLocation;
};
