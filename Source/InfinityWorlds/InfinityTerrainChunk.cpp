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

FLinearColor AInfinityTerrainChunk::GetBiomeColor(float Height, float Moisture) const
{
    // These are prototype terrain tints, not full biome simulation yet.
    if (Height < -HeightScale * 0.18f)
    {
        return FLinearColor(0.12f, 0.28f, 0.42f, 1.0f); // Low basin / water-like tint
    }

    if (Height > HeightScale * 0.58f)
    {
        return FLinearColor(0.88f, 0.89f, 0.86f, 1.0f); // Snowy peaks
    }

    if (Moisture < -0.22f)
    {
        return FLinearColor(0.72f, 0.58f, 0.32f, 1.0f); // Dry / desert
    }

    if (Moisture > 0.25f)
    {
        return FLinearColor(0.12f, 0.38f, 0.16f, 1.0f); // Humid / forest
    }

    return FLinearColor(0.42f, 0.52f, 0.24f, 1.0f); // Temperate plains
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
            // Global coordinates keep terrain and biome borders continuous
            // when two neighboring chunks sample their shared edge.
            const int32 GlobalX = ChunkCoordinate.X * (Side - 1) + X;
            const int32 GlobalY = ChunkCoordinate.Y * (Side - 1) + Y;

            const float WorldGridX = static_cast<float>(GlobalX) + SeedOffsetX;
            const float WorldGridY = static_cast<float>(GlobalY) + SeedOffsetY;
            const float NoiseX = WorldGridX * NoiseScale;
            const float NoiseY = WorldGridY * NoiseScale;

            const float BroadShape = FMath::PerlinNoise2D(FVector2D(NoiseX, NoiseY));
            const float Detail = FMath::PerlinNoise2D(FVector2D(NoiseX * 2.7f, NoiseY * 2.7f)) * 0.25f;
            const float Height = (BroadShape + Detail) * HeightScale;

            const float Moisture = FMath::PerlinNoise2D(
                FVector2D(WorldGridX * BiomeScale + 913.7f, WorldGridY * BiomeScale - 527.3f)
            );

            Vertices.Add(FVector(X * VertexSpacing, Y * VertexSpacing, Height));
            UVs.Add(FVector2D(
                static_cast<float>(X) / static_cast<float>(Side - 1),
                static_cast<float>(Y) / static_cast<float>(Side - 1)
            ));
            Colors.Add(GetBiomeColor(Height, Moisture));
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

    TerrainMesh->ClearAllMeshSections();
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