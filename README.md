# Projet CrashTech

**CY Tech – PréIngénieur MI4-L**

## Présentation

CrashTech est un programme développé en langage C qui permet d'analyser des données relatives aux accidents de la route à partir de fichiers CSV.

Le programme propose trois modes de fonctionnement :

- **YEAR_DATA :** consultation de statistiques sur les accidents par année.
- **AGE_DATA :** étude de la répartition des personnes impliquées selon leur âge, leur genre et leur type d'usager.
- **CRASH_DATA :** recherche d'un accident et consultation des véhicules et des victimes associés.

## Organisation du projet

```text
Projet-Crash-Tech/
├── Code/
│   ├── AGE_DATA/
│   ├── CRASH_DATA/
│   ├── YEAR_DATA/
│   └── main.c
├── Makefile
└── README.md
```

## Compilation

Depuis le dossier principal du projet :

```bash
make
```

Pour supprimer les fichiers générés :

```bash
make clean
```

## Utilisation

Le programme prend deux arguments : le mode souhaité et le chemin du fichier CSV.

```bash
./crashTech MODE fichier.csv
```

Exemples :

```bash
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

## Structures de données

Chaque module utilise une structure adaptée à son fonctionnement :

- **YEAR_DATA :** tableau de statistiques par année.
- **AGE_DATA :** liste chaînée regroupant les personnes par âge.
- **CRASH_DATA :** arbre AVL pour les accidents, listes chaînées pour les véhicules et les victimes.

## Environnement

Le projet est développé en C et peut être compilé sous Linux avec GCC et Make.

La compilation utilise notamment les options `-Wall` et `-Wextra` pour signaler les avertissements du compilateur.

Les tests comprennent des fichiers CSV triés et mélangés ainsi que des vérifications de gestion mémoire.

---

*Projet réalisé dans le cadre de la formation PréIngénieur à CY Tech.*








