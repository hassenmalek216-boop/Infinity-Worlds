#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InfinityWorldsChunkManager.generated.h"

class AInfinityTerrainChunk;

/**
 * Keeps a square of terrain chunks around Player 0 and removes distant chunks.
 * Place one manager actor in the level.
 */
UCLASS()
class AInfinityWorldsChunkManager : public AActor
{
    GENERATED_BODY()

public:
    AInfinityWorldsChunkManager();

    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming", meta = (ClampMin = "2", ClampMax = "129"))
    int32 VerticesPerSide = 33;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming", meta = (ClampMin = "1.0"))
    float VertexSpacing = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming", meta = (ClampMin = "0"))
    float HeightScale = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming", meta = (ClampMin = "0.00001"))
    float NoiseScale = 0.004f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming")
    int32 RandomSeed = 42;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming", meta = (ClampMin = "1", ClampMax = "8"))
    int32 ChunkRenderRadius = 2;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Streaming")
    float UpdateInterval = 0.25f;

private:
    UPROPERTY()
    TMap<FIntPoint, TObjectPtr<AInfinityTerrainChunk>> LoadedChunks;

    float TimeUntilUpdate = 0.0f;

    void UpdateChunks();
};