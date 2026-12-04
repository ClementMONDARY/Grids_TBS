#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OccupiableCell_Base.generated.h"

class UStaticMeshComponent;

UCLASS()
class GRIDSBASE_API AOccupiableCell_Base : public AActor
{
	GENERATED_BODY()

public:
	AOccupiableCell_Base();

#if WITH_EDITOR
	virtual void PostEditMove(bool bFinished) override;
#endif

protected:
	UPROPERTY(VisibleAnywhere, Category = "Grid")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	TObjectPtr<UStaticMeshComponent> Mesh;
};
