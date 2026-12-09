# Prototype 2 — Streaming de chunks 3D

## Objectif
Le monde n'est plus construit en une seule grande surface. Le gestionnaire garde autour du joueur une zone carrée de chunks, crée les morceaux manquants et détruit ceux qui sont trop éloignés.

## Fichiers ajoutés
- `InfinityTerrainChunk.h/.cpp` : génère un morceau de terrain lisse.
- `InfinityWorldsChunkManager.h/.cpp` : suit le joueur, charge les chunks proches et décharge les chunks éloignés.

## Mise en place dans Unreal Engine
1. Ouvrir le projet Infinity Worlds.
2. Vérifier que le plugin **Procedural Mesh Component** est activé (il est déjà déclaré dans le projet).
3. Compiler le module C++.
4. Créer un niveau de test avec un Pawn ou Character jouable.
5. Ajouter un acteur **InfinityWorldsChunkManager** dans le niveau.
6. Lancer Play et déplacer le personnage : les chunks doivent apparaître autour de lui et disparaître derrière lui.

## Réglages de départ
- Vertices Per Side : 33
- Vertex Spacing : 100
- Chunk Render Radius : 2 (jusqu'à 25 chunks dans une zone carrée)
- Height Scale : 800
- Noise Scale : 0.004
- Random Seed : 42

## Limites connues du prototype
- Le streaming est déclenché par le Pawn du joueur local numéro 0.
- La génération est encore effectuée sur le game thread ; ce prototype privilégie la simplicité avant l'optimisation.
- Le terrain est une surface carrée, pas encore une planète sphérique.
- Les normales aux frontières, les LOD, la sauvegarde du monde et le multijoueur ne sont pas encore traités.
- Le code doit être compilé et testé dans la version d'Unreal Engine utilisée par le projet.

## Étape suivante
Prototype 3 : améliorer les transitions entre chunks, ajouter les LOD et préparer les premiers biomes.