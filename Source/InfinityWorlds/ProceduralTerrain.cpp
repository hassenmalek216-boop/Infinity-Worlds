#include "ProceduralTerrain.h"
#include "ProceduralMeshComponent.h"

AProceduralTerrain::AProceduralTerrain()
{
    PrimaryActorTick.bCanEverTick = false;

    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("TerrainMesh"));
    SetRootComponent(TerrainMesh);
    TerrainMesh->bUseAsyncCooking = true;
}

void AProceduralTerrain::BeginPlay()
{
    Super::BeginPlay();
    GenerateTerrain();
}

void AProceduralTerrain::GenerateTerrain()
{
    if (!TerrainMesh || VerticesPerSide < 2)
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

    // Offset the noise coordinates with the seed so different seeds
    // produce different landscapes while keeping the terrain repeatable.
    const float SeedOffsetX = static_cast<float>(RandomSeed) * 17.13f;
    const float SeedOffsetY = static_cast<float>(RandomSeed) * 31.71f;

    for (int32 Y = 0; Y < Side; ++Y)
    {
        for (int32 X = 0; X < Side; ++X)
        {
            const float NoiseX = (static_cast<float>(X) + SeedOffsetX) * NoiseScale;
            const float NoiseY = (static_cast<float>(Y) + SeedOffsetY) * NoiseScale;

            const float BroadShape = FMath::PerlinNoise2D(FVector2D(NoiseX, NoiseY));
            const float Detail = FMath::PerlinNoise2D(FVector2D(NoiseX * 2.7f, NoiseY * 2.7f)) * 0.25f;
            const float Height = (BroadShape + Detail) * HeightScale;

            Vertices.Add(FVector(
                static_cast<float>(X) * VertexSpacing,
                static_cast<float>(Y) * VertexSpacing,
                Height
            ));

            UVs.Add(FVector2D(
                static_cast<float>(X) / static_cast<float>(Side - 1),
                static_cast<float>(Y) / static_cast<float>(Side - 1)
            ));

            const float NormalizedHeight = FMath::GetMappedRangeValueClamped(
                FVector2D(-HeightScale, HeightScale),
                FVector2D(0.0f, 1.0f),
                Height
            );
            Colors.Add(FLinearColor(
                0.15f + NormalizedHeight * 0.45f,
                0.28f + NormalizedHeight * 0.42f,
                0.12f + NormalizedHeight * 0.35f,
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

            // Two triangles form each quad in the terrain grid.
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