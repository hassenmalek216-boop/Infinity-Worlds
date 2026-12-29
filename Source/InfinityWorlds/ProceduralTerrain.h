#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProceduralTerrain.generated.h"

class UProceduralMeshComponent;
class UMaterialInterface;

/**
 * Prototype 1: creates a smooth procedural terrain grid.
 * Place this actor in a level, then press Play or use Generate Terrain in the editor.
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

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "10", ClampMax = "300"))
    int32 VerticesPerSide = 101;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "10.0"))
    float VertexSpacing = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "0.0"))
    float HeightScale = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "0.0001"))
    float NoiseScale = 0.015f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "1", ClampMax = "8"))
    int32 NoiseOctaves = 4;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "0.1", ClampMax = "0.9"))
    float Persistence = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain",
        meta = (ClampMin = "1.1", ClampMax = "4.0"))
    float Lacunarity = 2.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain")
    int32 RandomSeed = 42;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Terrain|Appearance")
    TObjectPtr<UMaterialInterface> TerrainMaterial = nullptr;

    UFUNCTION(BlueprintCallable, CallInEditor, Category = "Terrain")
    void GenerateTerrain();

private:
    float SampleTerrainHeight(float X, float Y) const;
    FLinearColor GetTerrainVertexColor(float Height) const;
};