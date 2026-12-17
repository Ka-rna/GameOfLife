# 🧬 Game of Life

Une implémentation du **Jeu de la vie de Conway** en C, animée directement dans le terminal.

```
░░░░░░░░░░░░░░░░░░░░
░░░█░░░░░░░░░░░░░░░░
░░░░█░░░░░░░░██░░░░░
░░███░░░░░░░░██░░░░░
░░░░░░░░░░░░░░░░░░░░
░░░░░░░░░███░░░░░░░░
░░░░░░░░░░░░░░░░░░░░
```

## 📖 Le principe

Le Jeu de la vie est un automate cellulaire imaginé par le mathématicien John Horton Conway en 1970. La grille est composée de cellules **vivantes** (`█`) ou **mortes** (`░`). À chaque génération, chaque cellule évolue selon ses 8 voisines :

| État actuel | Voisines vivantes | État suivant |
|-------------|-------------------|--------------|
| Morte       | exactement 3      | 🟢 Naît      |
| Vivante     | 2 ou 3            | 🟢 Survit    |
| Vivante     | moins de 2        | 💀 Meurt (isolement) |
| Vivante     | plus de 3         | 💀 Meurt (surpopulation) |

## ✨ Fonctionnalités

- 🌍 **Grille torique** : les bords se rejoignent, une cellule qui sort à droite réapparaît à gauche (et pareil en haut/bas)
- 🎞️ **Animation fluide** dans le terminal grâce aux séquences ANSI, sans clignotement
- 🔤 **Affichage Unicode** avec support UTF-8 sous Windows

## 🛠️ Prérequis

- Un compilateur C, par exemple **GCC**
  - Windows : via [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-ucrt-x86_64-gcc`)
  - Linux : `gcc` est généralement disponible via le gestionnaire de paquets
- Un terminal qui gère l'UTF-8 et les codes ANSI (Windows Terminal, PowerShell, la plupart des terminaux Linux)

## 🚀 Compilation et exécution

```bash
gcc main.c -o gameoflife -Wall
```

Puis lancer :

```bash
# Windows
.\gameoflife.exe

# Linux
./gameoflife
```

Arrêter le programme avec `Ctrl + C`.

## ⚙️ Configuration

Les dimensions de la grille se règlent via les constantes dans le code source :

```c
#define HEIGHT 20
#define WIDTH  40
```

## 🧠 Fonctionnement du code

1. **Comptage des voisines** : pour chaque cellule, on parcourt les 8 cases autour d'elle. La fonction `imod` gère le modulo des indices négatifs pour rendre la grille torique.
2. **Calcul de la génération suivante** : les nouveaux états sont écrits dans une grille temporaire `next_grid`, pour que toutes les cellules soient calculées à partir de la même génération.
3. **Affichage** : le curseur est replacé en haut à gauche (`\033[H`) avant chaque affichage, ce qui écrase la génération précédente.

## 📚 Pour aller plus loin

- [Le Jeu de la vie sur Wikipédia](https://fr.wikipedia.org/wiki/Jeu_de_la_vie)
- [LifeWiki](https://conwaylife.com/wiki/) : un catalogue de motifs célèbres (planeurs, oscillateurs, canons…)

## 👤 Auteur

**Julien** — étudiant en développement d'applications à la HEPL
