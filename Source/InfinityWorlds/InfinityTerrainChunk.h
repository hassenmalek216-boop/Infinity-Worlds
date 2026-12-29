#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InfinityTerrainChunk.generated.h"

class UProceduralMeshComponent;

/** One seamless grid tile in the streamed world. */
UCLASS()
class AInfinityTerrainChunk : public AActor
{
    GENERATED_BODY()

public:
    AInfinityTerrainChunk();

    void InitializeChunk(
        FIntPoint InChunkCoordinate,
        int32 InVerticesPerSide,
        float InVertexSpacing,
        float InHeightScale,
        float InNoiseScale,
        int32 InRandomSeed
    );

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    FIntPoint ChunkCoordinate = FIntPoint::ZeroValue;
    int32 VerticesPerSide = 33;
    float VertexSpacing = 100.0f;
    float HeightScale = 800.0f;
    float NoiseScale = 0.004f;
    float BiomeScale = 0.0015f;
    int32 RandomSeed = 42;

    FLinearColor GetBiomeColor(float Height, float Moisture) const;
    void GenerateChunk();
};