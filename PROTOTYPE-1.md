# Prototype 1 — Terrain 3D

## Ce que ce prototype fait

- Génère une grille de terrain 3D lisse à partir de bruit de Perlin.
- Produit des variations de hauteur pour créer des collines et des reliefs.
- Permet de régler la résolution, l'espacement, la hauteur, l'échelle du bruit et la graine aléatoire dans Unreal Editor.
- Génère une collision pour que le terrain puisse être testé avec un personnage.

## Installation dans Unreal Engine

1. Installer Unreal Engine 5.
2. Ouvrir `InfinityWorlds.uproject`.
3. Si Unreal demande de reconstruire les modules, accepter après avoir installé les outils C++ requis.
4. Créer un niveau vide.
5. Ajouter un acteur **ProceduralTerrain** dans le niveau.
6. Lancer Play : le terrain est généré au démarrage.

Le plugin **Procedural Mesh Component** est activé dans le fichier projet.

## Limites actuelles

C'est une première surface de test, pas encore une planète complète :
- une seule zone carrée ;
- pas encore de streaming de chunks ;
- pas encore d'océans, de rivières, de biomes ou de végétation ;
- aucun système de civilisation pour le moment.

## Prochaine étape

Prototype 2 : découper le terrain en chunks et générer les zones autour du joueur pour agrandir le monde sans créer toute la surface d'un coup.