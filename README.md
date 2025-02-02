#Description project


#Authors
    -Montet Matthys
    -Arous Samir
    -Sidali Imane
    -SLIMANI Kenza

# Projet Jeu de Connexions

## Description
Ce projet implémente un jeu de puzzle basé sur une grille où les joueurs doivent connecter différentes pièces pour créer un réseau complet. Le jeu est composé de différentes pièces (segments, coins, jonctions en T, etc.) qui peuvent être tournées pour former des connexions continues.

## Fonctionnalités
- Différents types de pièces :
  - Cases vides
  - Points terminaux
  - Segments
  - Coins
  - Jonctions en T
  - Croix
- Rotation des pièces (sens horaire et anti-horaire)
- Historique des coups avec fonctions annuler/refaire
- Support des grilles avec bords connectés (wrapping)
- Interface en ligne de commande
- Dimensions de grille personnalisables
- Vérification des conditions de victoire
- Configuration de puzzle par défaut

## Prérequis de Compilation
- CMake (version 3.5 ou supérieure)
- Compilateur C supportant le standard C99
- Bibliothèque C standard

## Compilation du Projet
```bash
mkdir build
cd build
cmake ..
make
```

## Commandes de Jeu
- `h` : Afficher l'aide
- `r` : Réinitialiser la grille
- `q` : Quitter le jeu
- `c` : Tourner une pièce dans le sens horaire (suivi des coordonnées ligne et colonne)
- `a` : Tourner une pièce dans le sens anti-horaire (suivi des coordonnées ligne et colonne)
- `z` : Annuler le dernier coup
- `y` : Refaire le dernier coup

## Structure du Projet
- `game.c` : Implémentation de la logique principale du jeu
- `game_aux.c` : Fonctions auxiliaires pour l'affichage et les configurations par défaut
- `game_ext.c` : Fonctionnalités étendues (wrapping, taille de grille)
- `game_text.c` : Interface utilisateur textuelle
- `game_struct.h` : Définitions des structures de données
- `CMakeLists.txt` : Configuration de compilation

## Tests
Le projet inclut plusieurs suites de tests :
- `game_test_isidali` 
- `game_test_saarous` 
- `game_test_mamontet` 
- `game_test_keslimani`

Pour exécuter les tests :
```bash
make test
```

## Règles du Jeu
1. L'objectif est de créer un réseau connecté unique utilisant toutes les pièces
2. Chaque pièce doit être correctement connectée à ses pièces adjacentes
3. Toutes les connexions doivent correspondre (pas de demi-connexions)
4. Le jeu est gagné quand toutes les pièces sont correctement connectées en un seul réseau

## Détails Techniques
- Représentation de la grille via des tableaux 2D pour les formes et orientations
- Historique des coups implémenté avec une structure de file
- Support de tailles de grille variables
- Gestion de la mémoire avec allocation/libération appropriée
- Gestion des erreurs pour les coups invalides et opérations mémoire

## Exemple d'Utilisation
```c
game g = game_default();    // Créer une nouvelle partie avec configuration par défaut
game_print(g);             // Afficher l'état actuel du jeu
game_play_move(g, 2, 3, 1); // Tourner la pièce en position (2,3) dans le sens horaire
if (game_won(g)) {         // Vérifier si la partie est gagnée
    printf("Félicitations !\n");
}
game_delete(g);            // Nettoyer
```

## Gestion des Erreurs
- Le jeu inclut une vérification exhaustive pour :
  - Coups invalides
  - Échecs d'allocation mémoire
  - Coordonnées hors limites
  - Déréférencement de pointeurs NULL
  - Orientations de pièces invalides

## Contribution
Pour contribuer à ce projet :
1. S'assurer que tous les tests passent
2. Suivre le style de code existant
3. Documenter les nouvelles fonctions et fonctionnalités
4. Mettre à jour les cas de test selon les besoins

## Gestion de la Mémoire
Le jeu implémente une gestion appropriée de la mémoire avec :
- Allocation de la structure de jeu et de la grille
- Libération de toutes les ressources
- Prévention des fuites mémoire
- Nettoyage correct de l'historique des coups