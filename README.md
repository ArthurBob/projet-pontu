# Projet Pontu

Moteur de jeu **Pontu** en C, réalisé en équipe à l'IG2I (École Centrale de Lille).

## À propos du projet

Ce projet a été réalisé dans le cadre du module de programmation C de l'IG2I (promotion 2026). Il implémente le jeu de plateau **Pontu** : 25 îles reliées par 40 ponts, sur lesquelles deux joueurs (rouges et bleus) déplacent leurs pions et leur roi, puis retirent un pont à chaque tour pour bloquer l'adversaire.

Le projet est découpé en deux programmes en ligne de commande, qui exportent chacun la position de jeu dans un fichier `.json` lisible par une page web de visualisation fournie :

- **Standalone** : une partie à deux joueurs avec saisie au clavier (phase de placement puis phase de jeu), validation des coups, détection de fin de partie et affichage du vainqueur. La position est sauvegardée à chaque coup.
- **Diag** : un outil qui prend un numéro de diagramme et une chaîne **FENRLE** (notation d'une position), demande une description à l'utilisateur et génère le fichier `.json` correspondant.

## Développé avec

[![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)](https://fr.wikipedia.org/wiki/C_(langage))
[![Make](https://img.shields.io/badge/Make-427819?style=for-the-badge&logo=gnu&logoColor=white)](https://www.gnu.org/software/make/)
[![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black)](https://developer.mozilla.org/fr/docs/Web/JavaScript)
[![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white)](https://developer.mozilla.org/fr/docs/Web/HTML)

## Démarrage

### Arborescence

```
projet-pontu/
├── 📁 build/          # Exécutables compilés, bibliothèque et script dyn.sh
├── 📁 diag/           # Générateur de diagrammes (FENRLE → JSON)
├── 📁 exemple/        # Programme d'exemple fourni
├── 📁 include/        # En-têtes (pontu.h, topologie.h)
├── 📁 libpontu/       # Bibliothèque du moteur de jeu
├── 📁 standalone/     # Partie à deux joueurs au clavier
├── 📁 web/            # Pages de visualisation (pontu-*.html)
├── 📄 makefile        # Compilation de tous les modules
├── 📄 tuto            # Guide de démarrage de l'équipe (Git, branches)
└── 📄 README.md       # Documentation du projet
```

### Prérequis

```
gcc
make
Un navigateur web (pour la visualisation)
```

### Installation

1. Cloner le dépôt :

```
git clone https://github.com/ArthurBob/projet-pontu.git
cd projet-pontu
```

2. Compiler tous les modules (bibliothèque, exemple, standalone, diag) :

```
make
```

Pour compiler en mode débogage (affichages `[DEBUG]` activés) :

```
make debug
```

3. Pour lancer les versions dynamiques (`.exe`), charger d'abord le chemin de la bibliothèque :

```
cd build
source dyn.sh
```

Les versions statiques (`.static`) se lancent directement.

## Utilisation

### Standalone : jouer une partie

```
./build/standalone.static [fichier_de_sortie]
```

Les joueurs placent d'abord leurs pièces, puis jouent à tour de rôle en saisissant `origine destination pont` (par exemple `12 13 8`). Si un joueur est bloqué, il saisit seulement le numéro du pont à retirer.

### Diag : générer un diagramme

```
./build/diag.static <numDiag> <FENRLE>
```

Le programme demande ensuite le nom du fichier de sortie et une description de la position.

### Visualisation

Ouvrir `web/pontu-standalone.html`, `web/pontu-diag.html` ou `web/pontu-refresh.html` dans un navigateur pour afficher les positions générées.

## Branches

| Branche | Contenu |
| --- | --- |
| `main` | Version de référence |
| `dev-standalone` | Développement du programme standalone |
| `dev-diag` | Développement du générateur de diagrammes |

## Équipe

Mathis Bourguignon
[GitHub](https://github.com/faoxii)

Arthur Bobeuf
[GitHub](https://github.com/ArthurBob)

Lucas Lefebvre

Matisse Vanwaelscappel

*Dépôt d'origine : [faoxii/projet-c-pontu](https://github.com/faoxii/projet-c-pontu)*
