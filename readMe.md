# Auteurs
- ELLIOT SHEPHERD SHEE15060600
- ANTHONY DESBIENS  DESA07010400
- WILLIAM MARTEL MARW31050600

## Compilation

Prérequis : `g++` avec prise en charge de C++17.

### Linux / macOS

Depuis la racine du projet, exécuter :

```bash
g++ -std=c++17 -Wall -Wextra \
  -Isrc/Game -Isrc/Graph -Isrc/astres \
  src/main.cpp src/Game/game.cpp src/Graph/Graph.cpp \
  src/astres/planete.cpp src/astres/vaisseaux.cpp \
  -o vitesse-spatiale
```

### Windows (PowerShell ou invite de commandes)

Installer MinGW-w64 et ajouter le dossier contenant `g++.exe` à la variable
d'environnement `PATH`. Vérifier que le compilateur est accessible avec :

```powershell
g++ --version
```

Depuis la racine du projet, exécuter cette commande sur une seule ligne :

```powershell
g++ -std=c++17 -Wall -Wextra -Isrc/Game -Isrc/Graph -Isrc/astres src/main.cpp src/Game/game.cpp src/Graph/Graph.cpp src/astres/planete.cpp src/astres/vaisseaux.cpp -o vitesse-spatiale.exe
```

## Exécution

Depuis la racine du projet, lancer le programme avec le fichier de transactions :

Sous Linux / macOS :

```bash
./vitesse-spatiale fichierTransactions.txt
```

Sous Windows (PowerShell ou invite de commandes) :

```powershell
.\vitesse-spatiale.exe fichierTransactions.txt
```

Le fichier de transactions fourni utilise `Planetes20nations.txt` et
`Vaisseaux4.txt`, présents à la racine. Les chemins indiqués dans les
transactions sont relatifs au répertoire depuis lequel le programme est lancé.
Les commandes qui précisent un fichier de sortie y écrivent leurs résultats.


## Déclaration d’utilisation de l’intelligence artificielle
Nous avons utiliser l'IA pour valider qu'il n'y a pas de "dangling pointer" ni de fuite de mémoire.
Nous l'avons utilser pour poser nos questions lors de la conception du graph et expliquer certaines notions.
