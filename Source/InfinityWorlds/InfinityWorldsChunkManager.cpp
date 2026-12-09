#include "InfinityWorldsChunkManager.h"
#include "InfinityTerrainChunk.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

AInfinityWorldsChunkManager::AInfinityWorldsChunkManager()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.0f;
}

void AInfinityWorldsChunkManager::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    TimeUntilUpdate -= DeltaSeconds;
    if (TimeUntilUpdate <= 0.0f)
    {
        UpdateChunks();
        TimeUntilUpdate = FMath::Max(0.05f, UpdateInterval);
    }
}

void AInfinityWorldsChunkManager::UpdateChunks()
{
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn || !GetWorld())
    {
        return;
    }

    const int32 Side = FMath::Max(2, VerticesPerSide);
    const float ChunkWorldSize = (Side - 1) * FMath::Max(1.0f, VertexSpacing);
    const FVector PlayerLocation = PlayerPawn->GetActorLocation();

    const FIntPoint CenterChunk(
        FMath::FloorToInt(PlayerLocation.X / ChunkWorldSize),
        FMath::FloorToInt(PlayerLocation.Y / ChunkWorldSize)
    );

    TSet<FIntPoint> DesiredChunks;
    for (int32 Y = -ChunkRenderRadius; Y <= ChunkRenderRadius; ++Y)
    {
        for (int32 X = -ChunkRenderRadius; X <= ChunkRenderRadius; ++X)
        {
            const FIntPoint Coordinate(CenterChunk.X + X, CenterChunk.Y + Y);
            DesiredChunks.Add(Coordinate);

            if (!LoadedChunks.Contains(Coordinate))
            {
                AInfinityTerrainChunk* NewChunk = GetWorld()->SpawnActor<AInfinityTerrainChunk>();
                if (NewChunk)
                {
                    NewChunk->InitializeChunk(
                        Coordinate,
                        Side,
                        VertexSpacing,
                        HeightScale,
                        NoiseScale,
                        RandomSeed
                    );
                    LoadedChunks.Add(Coordinate, NewChunk);
                }
            }
        }
    }

    for (auto It = LoadedChunks.CreateIterator(); It; ++It)
    {
        if (!DesiredChunks.Contains(It.Key()))
        {
            if (It.Value())
            {
                It.Value()->Destroy();
            }
            It.RemoveCurrent();
        }
    }
}