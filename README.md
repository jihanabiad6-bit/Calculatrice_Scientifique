# Calculatrice Scientifique (C / Win32)

Calculatrice scientifique avec interface graphique, écrite en langage C avec l'API Windows (Win32). Elle propose un affichage, un clavier de boutons et un historique des calculs.

## Fonctionnalités

- Opérations de base : `+`, `-`, `*`, `/`
- Puissance `^` et modulo `%`
- Fonctions trigonométriques (en **degrés**) : `sin(`, `cos(`, `tan(`
- `sqrt(`, `abs(`, `exp(`, racine n-ième `nrt(n,x)`
- Constante `PI`
- Historique des calculs (50 entrées max) avec bouton `CLS` pour l'effacer
- Boutons `C` (tout effacer) et `<x|` (effacer le dernier caractère)

## Prérequis

- Windows
- Compilateur GCC via [MinGW-w64](https://www.mingw-w64.org/) ou [MSYS2](https://www.msys2.org/)

##  Compilation

```bash
gcc calculatrice.c -o calculatrice.exe -lm -mwindows
```

Ou avec le Makefile :

```bash
make
```

## Installation et exécution

### 1. Installer le compilateur (si besoin)

Installe [MSYS2](https://www.msys2.org/), ouvre le terminal **MSYS2 UCRT64** et lance :

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
```

Vérifie l'installation :

```bash
gcc --version
```

### 2. Cloner le projet

```bash
git clone https://github.com/TON_PSEUDO/calculatrice-scientifique.git
cd calculatrice-scientifique
```

### 3. Compiler

```bash
gcc calculatrice.c -o calculatrice.exe -lm -mwindows
```

Ou avec le Makefile :

```bash
make
```

### 4. Lancer la calculatrice

**PowerShell ou cmd :**

```bash
.\calculatrice.exe
```

**Git Bash ou MSYS2 :**

```bash
./calculatrice.exe
```

Tu peux aussi double-cliquer sur `calculatrice.exe` dans l'explorateur de fichiers.

### Compilation avec affichage de la console (pour déboguer)

Retire l'option `-mwindows` pour voir les messages d'erreur dans le terminal :

```bash
gcc calculatrice.c -o calculatrice.exe -lm
```

## Limitations connues

- Pas de priorité des opérateurs : `2+3*4` donne `20`, pas `14`.
- Les fonctions (`sin(`, `sqrt(`…) s'utilisent seules, par exemple `sin(30)`, et ne se combinent pas avec d'autres opérations.
- Les parenthèses ne sont pas gérées dans les expressions classiques.
- Division par zéro : le résultat affiché est `0`.

## Améliorations possibles

- Parser d'expressions complet (priorités, parenthèses imbriquées)
- Gestion des erreurs avec message dédié
- Saisie au clavier

## Auteure

**Jihan Abiad**, étudiante en informatique et développement digital, ESTT Tétouan.
