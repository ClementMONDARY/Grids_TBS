#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridEntity_Base.generated.h"

class UStaticMeshComponent;

UCLASS()
class GRIDS_TBS_API AGridEntity_Base : public AActor
{
	GENERATED_BODY()

public:
	AGridEntity_Base();
	void BeginMove(FIntPoint Target);
	virtual void Tick(float DeltaTime) override;
	bool IsMoving() const { return bIsMoving; }
	
#if WITH_EDITOR
	virtual void PostEditMove(bool bFinished) override;
#endif

protected:
	bool bIsMoving = false;
	FVector TargetPosition;
	
	float MoveAlpha = 0.f;
	FVector MoveStartLocation;
	FVector MoveTargetLocation;
	
	void CompleteMove();
	
	UPROPERTY(VisibleAnywhere, Category = "Grid")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	UPROPERTY(EditAnywhere, Category = "Grid", meta = (ClampMin = "0", Units = "Seconds"))
	float MoveDuration = 0.5f;
};
