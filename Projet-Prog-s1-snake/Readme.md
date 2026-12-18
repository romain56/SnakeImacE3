# Snake

Ce projet propose deux versions du jeu Snake en C++ : une version graphique avec Raylib et une version jouable dans le terminal.

## Prérequis

- CMake 3.20 ou une version plus récente
- Un compilateur C++17
- Une connexion internet lors de la première compilation pour télécharger Raylib et `terminal_ctrl`

## Compilation

Depuis la racine du projet, configure puis compile les deux versions :

```sh
cmake -S . -B build
cmake --build build -j 2
```

La première compilation peut prendre plus de temps, car les dépendances sont téléchargées et compilées.

## Lancement

Version graphique :

```sh
./build/SnakeIterface
```

Version terminal :

```sh
./build/SnakeTerminal
```

Au lancement, choisis la taille du plateau, puis le niveau de difficulté.

## Commandes

- Version graphique : utilise les flèches pour diriger le serpent et ferme la fenêtre pour quitter.
- Version terminal : utilise les flèches pour diriger le serpent et Échap pour quitter.

## Règles et objets

Ramasse les nourritures pour augmenter le score. Après deux nourritures, le jeu passe au niveau suivant, qui ajoute des obstacles. Le nombre de nourritures présentes dépend de la taille du plateau.

Un fantôme poursuit le serpent. Toucher ce fantôme, un mur ou son propre corps termine la partie, sauf pendant l'effet de l'objet fantôme.

Deux objets peuvent apparaître pendant la partie :

- Le freezeur bleu empêche temporairement le serpent de grandir.
- L'objet fantôme violet permet à la tête de traverser les murs et le corps. En traversant une bordure, le serpent réapparaît de l'autre côté du plateau.

Le score final est affiché à la fin de la partie.

## Organisation des fichiers

- `src/main.cpp` : version graphique avec Raylib.
- `src/main_terminal.cpp` : version terminal.
- `src/Position.hpp` : structure des coordonnées sur la grille.
- `src/Snake.hpp` et `src/Snake.cpp` : données et déplacements du serpent.

## Problèmes rencontrés

Pendant le développement, j'ai eu des délais dans les déplacements et des erreurs de collision lorsque j'ai essayé les positions en float. J'ai ensuite repris les déplacements case par case avec des coordonnées entières.
