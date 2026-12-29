# Prototype 1 — Générateur de terrain 3D

## Fonctionnalités

- Génère une grille de terrain lisse à partir de bruit de Perlin multi-octave.
- Produit collines, vallées et reliefs avec plusieurs niveaux de détail.
- Paramètres réglables dans Unreal Editor : résolution, espacement, hauteur, fréquence, nombre d'octaves, persistance, lacunarité et graine.
- Génère des UV et des couleurs de sommets selon l'altitude.
- Demande au Procedural Mesh Component de calculer les normales et tangentes.
- Crée la collision de la surface pour les tests avec un personnage.
- Permet de lancer la génération au démarrage ou avec le bouton **Generate Terrain** dans l'éditeur.
- Permet d'assigner un matériau au terrain.

## Installation

1. Ouvrir `InfinityWorlds.uproject` dans Unreal Engine 5.
2. Vérifier que le plugin **Procedural Mesh Component** est activé.
3. Compiler le module C++.
4. Créer un niveau vide et placer un acteur **ProceduralTerrain**.
5. Lancer Play, ou sélectionner l'acteur et utiliser **Generate Terrain** dans le panneau Details.
6. Pour afficher les couleurs de sommets, utiliser un matériau Unreal qui lit le nœud **Vertex Color**.

## Réglages de départ

- Vertices Per Side : 101
- Vertex Spacing : 100
- Height Scale : 800
- Noise Scale : 0.015
- Noise Octaves : 4
- Persistence : 0.5
- Lacunarity : 2.0
- Random Seed : 42

## Limites

Ce prototype est une surface carrée de démonstration. Ce n'est pas encore une planète sphérique. Il ne contient pas encore de streaming de chunks, d'océans, de rivières, de biomes autonomes, de végétation ou de simulation climatique.

## Étape suivante

Prototype 2 : répartir le terrain en chunks chargés autour du joueur.
