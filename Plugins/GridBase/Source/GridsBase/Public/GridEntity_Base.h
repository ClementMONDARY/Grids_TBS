#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridEntity_Base.generated.h"

class UStaticMeshComponent;

UCLASS()
class GRIDSBASE_API AGridEntity_Base : public AActor
{
	GENERATED_BODY()

public:
	AGridEntity_Base();

#if WITH_EDITOR
	virtual void PostEditMove(bool bFinished) override;
#endif

protected:
	UPROPERTY(VisibleAnywhere, Category = "Grid")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid")
	TObjectPtr<UStaticMeshComponent> Mesh;
};
