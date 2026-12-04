#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Grid_Base.generated.h"

class UCameraComponent;

UCLASS()
class GRIDSBASE_API AGrid_Base : public AActor
{
	GENERATED_BODY()

public:
	AGrid_Base();

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1"))
	float CellSize = 100.f;

	//Used to frame the camera :
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1"))
	FIntPoint Dimensions = FIntPoint(10, 10);

	
	FVector CellToWorld(FIntPoint Cell) const;
	FIntPoint WorldToCell(const FVector& WorldLocation) const;

	//Statric function to get the first grid of the world (or nullptr if empty) :
	static AGrid_Base* FindInWorld(UWorld* World);

#if WITH_EDITOR
	// Moves Actor to the center of its cell, keeping its height.
	static void SnapToGrid(AActor& Actor);
#endif

protected:
	UPROPERTY(VisibleAnywhere, Category = "Grid")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Grid")
	TObjectPtr<UCameraComponent> Camera;
};
