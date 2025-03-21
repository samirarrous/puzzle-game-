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
Voici une version mise à jour de la description du projet incluant les détails sur l'interface graphique et le concept des tuyaux (pipes) :


**## Interface Graphique**
L'interface graphique utilise SDL2 pour afficher :
- Une fenêtre principale contenant la grille de jeu
- Des textures pour chaque type de pièce (vides, terminaux, segments, coins, T, croix)
- Un fond d'écran personnalisé
- Une icône d'aide avec instructions
- Messages de victoire

Les fonctionnalités incluent :
- Détection des clics sur les pièces pour les faire pivoter
- Mise à jour en temps réel des connexions
- Affichage visuel du flux d'eau passant par les tuyaux connectés
- Centrage automatique de la grille selon la taille de la fenêtre

**## Concept de Jeu**
Le jeu consiste à connecter des tuyaux (pipes) pour permettre à l'eau de circuler entre les points d'extrémités :
- Les extrémités (end points) sont les sources/puits d'eau
- L'eau ne passe que par les tuyaux correctement connectés
- Les tuyaux doivent former un réseau continu sans fuites
- L'objectif est de connecter toutes les extrémités ensemble

**## Nouvelles Fonctionnalités**
- Visualisation du passage de l'eau avec coloration des tuyaux connectés
- Animation du flux d'eau dans les tuyaux
- Icônes spécifiques pour les extrémités et tuyaux actifs
- Fenêtre d'instructions accessibles via bouton "help"

**## Modifications Structure Projet**
Ajout des fichiers:
- `graphics.c` : Gestion de l'interface graphique SDL2
- `textures.c` : Chargement et gestion des textures
- `events.c` : Gestion des événements utilisateurs
- `render.c` : Fonctions de rendu

**## Règles du Jeu Mises à Jour**
1. Connecter tous les points d'extrémités via des tuyaux
2. Former un réseau continu sans fuites
3. Permettre à l'eau de circuler librement entre toutes les extrémités
4. Utiliser toutes les pièces nécessaires
Éléments Visuels  

    Grille de jeu  : La grille est affichée au centre de la fenêtre, avec chaque cellule représentant une pièce (vide, terminale, segment, coin, T, croix, etc.).
    Textures des pièces  : Chaque type de pièce a une texture unique qui change en fonction de son orientation.
    Fond d'écran personnalisé  : Un arrière-plan décoratif est utilisé pour améliorer l'esthétique.
    Icône d'aide  : Une icône "help" en haut à gauche permet d'accéder aux instructions du jeu.
    Messages de victoire  : Lorsque le joueur réussit à connecter toutes les extrémités, un message de félicitations s'affiche.
     

Interactions Utilisateur  

Voici comment interagir avec l'interface graphique pour jouer au jeu : 

    Rotation des pièces  : 
        Cliquez sur une pièce pour la faire pivoter dans le sens horaire.
        Les pièces se réorientent automatiquement pour tenter de former des connexions valides.
         

    Affichage des connexions  : 
        Les tuyaux correctement connectés sont mis en évidence par une coloration spécifique (par exemple, en bleu pour représenter l'eau).
        Les pièces non connectées ou mal orientées restent neutres.
         

    Animation du flux d'eau  : 
        Lorsque des tuyaux sont correctement connectés, une animation montre le passage de l'eau à travers ces tuyaux.
        Cette visualisation aide les joueurs à comprendre l'état actuel du réseau.
         

    Bouton "Help"  : 
        Cliquez sur l'icône "help" en haut à gauche pour ouvrir une fenêtre d'instructions.
        La fenêtre d'aide contient des explications claires sur les règles du jeu et les commandes disponibles.
         

    Détection des clics  : 
        Les clics sur les pièces sont détectés avec précision grâce à des calculs dynamiques basés sur la taille de la grille et des cellules.
        Les marges autour de la grille garantissent que les interactions restent fluides et intuitives.
         

    Commandes clavier  : 
        Z  : Annuler le dernier coup.
        Y  : Refaire le dernier coup annulé.
        R  : Mélanger aléatoirement l'orientation des pièces.
        S  : Sauvegarder la partie actuelle.
        F  : Résoudre automatiquement la grille.
        Échap  : Quitter le jeu.
         

    Centrage automatique  : 
        La grille est toujours centrée dans la fenêtre, même si elle n'est pas carrée.
        Les dimensions des cellules et les marges sont recalculées dynamiquement en fonction de la taille de la fenêtre.
         

    Vérification des conditions de victoire  : 
        Lorsque toutes les extrémités sont connectées via des tuyaux valides, un message de félicitations apparaît à l'écran.
        Le jeu vérifie automatiquement si toutes les connexions sont correctes après chaque mouvement.
         
     

Exemple d'Interaction  

    Démarrage du jeu  : 
        Lorsque vous lancez le jeu, une grille est affichée avec des pièces disposées aléatoirement.
        Les extrémités (sources/puits d'eau) sont mises en évidence.
         

    Jouer une partie  : 
        Cliquez sur une pièce pour la faire pivoter.
        Observez les connexions se former ou se rompre en temps réel.
        Utilisez les commandes clavier pour annuler, refaire, ou résoudre la grille.
         

    Victoire  : 
        Lorsque toutes les extrémités sont connectées, une animation montre le flux d'eau parcourant le réseau.
        Un message "Félicitations !" apparaît à l'écran.
         
     