# Snake

jeu Snake en C++ avec une fenêtre graphique créée avec Raylib.


## Compilation

Depuis la racine du projet :

```sh
cmake -S . -B build
cmake --build build -j 2
```

La première compilation peut prendre plus de temps, car les dépendances sont téléchargées et compilées.

## Lancement

```sh
./build/SnakeIterface
```

Le jeu demande dans le terminal de choisir la taille du plateau :

1. Petit : 15 × 15
2. Moyen : 20 × 20
3. Grand : 30 × 20

## Commandes

- Flèches du clavier : changer la direction du serpent
- Bouton de fermeture de la fenêtre ou Échap : quitter

## Règles

Ramasse les pommes pour augmenter le score. Après deux pommes, le jeu passe au niveau suivant, qui ajoute des obstacles. Toucher un mur ou son propre corps termine la partie.

## État du projet

Le jeu est en cours de développement. Les règles, l’affichage et la gestion des niveaux peuvent évoluer.

## probleme rencontrer :

quand j'ai coder les deplacement je me suis retrouvé a avoir des délais a chaque touche ne faisant d'actualisation que tous les 3 images par secondes. Pour eviter cela je suis passer a 60 fps et passer les positions en float. cependant cela entrainer des marges erreurs avec les collisions du corps.