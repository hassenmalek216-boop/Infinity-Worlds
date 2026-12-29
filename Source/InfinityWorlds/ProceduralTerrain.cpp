#include "ProceduralTerrain.h"
#include "ProceduralMeshComponent.h"

AProceduralTerrain::AProceduralTerrain()
{
    PrimaryActorTick.bCanEverTick = false;

    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("TerrainMesh"));
    SetRootComponent(TerrainMesh);
    TerrainMesh->bUseAsyncCooking = true;
    TerrainMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}

void AProceduralTerrain::BeginPlay()
{
    Super::BeginPlay();
    GenerateTerrain();
}

float AProceduralTerrain::SampleTerrainHeight(float X, float Y) const
{
    const float SeedOffsetX = static_cast<float>(RandomSeed) * 17.13f;
    const float SeedOffsetY = static_cast<float>(RandomSeed) * 31.71f;

    float Amplitude = 1.0f;
    float Frequency = NoiseScale;
    float Total = 0.0f;
    float AmplitudeSum = 0.0f;

    const int32 Octaves = FMath::Clamp(NoiseOctaves, 1, 8);

    for (int32 Octave = 0; Octave < Octaves; ++Octave)
    {
        const FVector2D Sample(
            (X + SeedOffsetX) * Frequency,
            (Y + SeedOffsetY) * Frequency
        );

        Total += FMath::PerlinNoise2D(Sample) * Amplitude;
        AmplitudeSum += Amplitude;

        Amplitude *= Persistence;
        Frequency *= Lacunarity;
    }

    if (AmplitudeSum <= SMALL_NUMBER)
    {
        return 0.0f;
    }

    return (Total / AmplitudeSum) * HeightScale;
}

FLinearColor AProceduralTerrain::GetTerrainVertexColor(float Height) const
{
    const float SafeHeightScale = FMath::Max(HeightScale, 1.0f);
    const float H = FMath::GetMappedRangeValueClamped(
        FVector2D(-SafeHeightScale, SafeHeightScale),
        FVector2D(0.0f, 1.0f),
        Height
    );

    if (H > 0.82f)
    {
        return FLinearColor(0.88f, 0.90f, 0.92f, 1.0f); // High peaks
    }

    if (H > 0.62f)
    {
        return FLinearColor(0.38f, 0.39f, 0.34f, 1.0f); // Rocky slopes
    }

    if (H < 0.30f)
    {
        return FLinearColor(0.16f, 0.30f, 0.18f, 1.0f); // Low valleys
    }

    return FLinearColor(0.30f, 0.48f, 0.22f, 1.0f); // Green hills
}

void AProceduralTerrain::GenerateTerrain()
{
    if (!TerrainMesh)
    {
        return;
    }

    const int32 Side = FMath::Clamp(VerticesPerSide, 10, 300);
    const float SafeSpacing = FMath::Max(VertexSpacing, 10.0f);
    const int32 VertexCount = Side * Side;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;

    Vertices.Reserve(VertexCount);
    UVs.Reserve(VertexCount);
    Colors.Reserve(VertexCount);
    Triangles.Reserve((Side - 1) * (Side - 1) * 6);

    for (int32 Y = 0; Y < Side; ++Y)
    {
        for (int32 X = 0; X < Side; ++X)
        {
            const float Height = SampleTerrainHeight(
                static_cast<float>(X),
                static_cast<float>(Y)
            );

            Vertices.Add(FVector(
                static_cast<float>(X) * SafeSpacing,
                static_cast<float>(Y) * SafeSpacing,
                Height
            ));

            UVs.Add(FVector2D(
                static_cast<float>(X) / static_cast<float>(Side - 1),
                static_cast<float>(Y) / static_cast<float>(Side - 1)
            ));

            Colors.Add(GetTerrainVertexColor(Height));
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

            // Two triangles form one quad. Winding faces upward.
            Triangles.Add(A);
            Triangles.Add(C);
            Triangles.Add(B);

            Triangles.Add(B);
            Triangles.Add(C);
            Triangles.Add(D);
        }
    }

    TerrainMesh->ClearAllMeshSections();

    // Empty normals/tangents let ProceduralMeshComponent calculate them.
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

    if (TerrainMaterial)
    {
        TerrainMesh->SetMaterial(0, TerrainMaterial);
    }
}