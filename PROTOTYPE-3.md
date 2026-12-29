# Prototype 3 — Premiers biomes visuels

## Ajout
Le terrain généré par chunks reçoit maintenant une coloration procédurale déterminée par deux champs de bruit continus : l'altitude et l'humidité.

- Relief bas : teinte bleuâtre de prototype.
- Sommets élevés : teinte neige.
- Zones sèches : teinte sable / désert.
- Zones humides : teinte forêt.
- Zones intermédiaires : teinte prairie.

Les calculs utilisent les coordonnées globales du monde, et non les coordonnées locales du chunk. Deux chunks voisins calculent donc les mêmes valeurs sur leur bord commun : les transitions de couleur ne doivent pas créer de couture artificielle.

## Fichiers modifiés
- `Source/InfinityWorlds/InfinityTerrainChunk.h`
- `Source/InfinityWorlds/InfinityTerrainChunk.cpp`

## Limites
Ce prototype ajoute uniquement des teintes de terrain. Il ne crée pas encore de véritables océans, arbres, climats, saisons ou règles écologiques. Le rendu dépend aussi d'un matériau Unreal qui lit les couleurs de sommets (`Vertex Color`).

## Test dans Unreal Engine
1. Compiler le module C++.
2. Ouvrir le niveau de test avec le gestionnaire de chunks.
3. Vérifier que les chunks chargent et se déchargent pendant le déplacement.
4. Vérifier les coutures entre chunks et le rendu des couleurs avec un matériau utilisant Vertex Color.

## Étape suivante
Prototype 4 : transformer progressivement le terrain carré en planète sphérique, en conservant un échantillonnage continu aux frontières des zones.
