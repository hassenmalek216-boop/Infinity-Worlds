#include "InfinityTerrainChunk.h"
#include "ProceduralMeshComponent.h"

AInfinityTerrainChunk::AInfinityTerrainChunk()
{
    PrimaryActorTick.bCanEverTick = false;

    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("TerrainMesh"));
    SetRootComponent(TerrainMesh);
    TerrainMesh->bUseAsyncCooking = true;
}

void AInfinityTerrainChunk::InitializeChunk(
    FIntPoint InChunkCoordinate,
    int32 InVerticesPerSide,
    float InVertexSpacing,
    float InHeightScale,
    float InNoiseScale,
    int32 InRandomSeed)
{
    ChunkCoordinate = InChunkCoordinate;
    VerticesPerSide = FMath::Max(2, InVerticesPerSide);
    VertexSpacing = FMath::Max(1.0f, InVertexSpacing);
    HeightScale = FMath::Max(0.0f, InHeightScale);
    NoiseScale = FMath::Max(0.00001f, InNoiseScale);
    RandomSeed = InRandomSeed;

    const float ChunkWorldSize = (VerticesPerSide - 1) * VertexSpacing;
    SetActorLocation(FVector(
        ChunkCoordinate.X * ChunkWorldSize,
        ChunkCoordinate.Y * ChunkWorldSize,
        0.0f
    ));

    GenerateChunk();
}

void AInfinityTerrainChunk::GenerateChunk()
{
    if (!TerrainMesh)
    {
        return;
    }

    const int32 Side = VerticesPerSide;
    const int32 VertexCount = Side * Side;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    Vertices.Reserve(VertexCount);
    UVs.Reserve(VertexCount);
    Colors.Reserve(VertexCount);
    Triangles.Reserve((Side - 1) * (Side - 1) * 6);

    const float SeedOffsetX = static_cast<float>(RandomSeed) * 17.13f;
    const float SeedOffsetY = static_cast<float>(RandomSeed) * 31.71f;

    for (int32 Y = 0; Y < Side; ++Y)
    {
        for (int32 X = 0; X < Side; ++X)
        {
            // Use global grid coordinates so adjacent chunks sample the same
            // noise values along their shared edge.
            const int32 GlobalX = ChunkCoordinate.X * (Side - 1) + X;
            const int32 GlobalY = ChunkCoordinate.Y * (Side - 1) + Y;

            const float NoiseX = (static_cast<float>(GlobalX) + SeedOffsetX) * NoiseScale;
            const float NoiseY = (static_cast<float>(GlobalY) + SeedOffsetY) * NoiseScale;

            const float BroadShape = FMath::PerlinNoise2D(FVector2D(NoiseX, NoiseY));
            const float Detail = FMath::PerlinNoise2D(FVector2D(NoiseX * 2.7f, NoiseY * 2.7f)) * 0.25f;
            const float Height = (BroadShape + Detail) * HeightScale;

            Vertices.Add(FVector(X * VertexSpacing, Y * VertexSpacing, Height));
            UVs.Add(FVector2D(
                static_cast<float>(X) / static_cast<float>(Side - 1),
                static_cast<float>(Y) / static_cast<float>(Side - 1)
            ));

            const float H = FMath::GetMappedRangeValueClamped(
                FVector2D(-HeightScale, HeightScale),
                FVector2D(0.0f, 1.0f),
                Height
            );
            Colors.Add(FLinearColor(
                0.15f + H * 0.45f,
                0.28f + H * 0.42f,
                0.12f + H * 0.35f,
                1.0f
            ));
        }
    }

    for (int32 Y = 0; Y < Side - 1; ++Y)
    {
        for (int32 X = 0; X < Side - 1; ++X)
        {
            const int32 A = X + Y * Side;
            const int32 B = A + 1;
            const int32 C = A + Side;
            const int32 D = C + 1;

            Triangles.Add(A);
            Triangles.Add(C);
            Triangles.Add(B);
            Triangles.Add(B);
            Triangles.Add(C);
            Triangles.Add(D);
        }
    }

    TerrainMesh->CreateMeshSection_LinearColor(
        0,
        Vertices,
        Triangles,
        TArray<FVector>(),
        UVs,
        Colors,
        TArray<FProcMeshTangent>(),
        true
    );
}