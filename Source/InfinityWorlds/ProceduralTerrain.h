#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralTerrain.generated.h"

class UProceduralMeshComponent;

/**
 * Prototype 1: creates a smooth, noise-based terrain grid.
 * Place this actor in a level to see the generated landscape.
 */
UCLASS()
class AProceduralTerrain : public AActor
{
    GENERATED_BODY()

public:
    AProceduralTerrain();

    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Terrain")
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain", meta = (ClampMin = "10", ClampMax = "300"))
    int32 VerticesPerSide = 101;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain", meta = (ClampMin = "10.0"))
    float VertexSpacing = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain", meta = (ClampMin = "0.0"))
    float HeightScale = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain", meta = (ClampMin = "0.0001"))
    float NoiseScale = 0.015f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain")
    int32 RandomSeed = 42;

    UFUNCTION(BlueprintCallable, CallInEditor, Category = "Terrain")
    void GenerateTerrain();
};