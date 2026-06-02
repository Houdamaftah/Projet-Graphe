# Projet tutoré — Ordonnancement de projets
**IS^IA3 / IS^IA2A3 — Graphes pour l'optimisation — 2025–2026**

---

## Contenu de l'archive

```
projet_ordonnancement/
├── README.md               ← ce fichier
├── main.c                  ← point d'entrée, orchestre les 6 étapes
├── graphe.h                ← définition des structures (Graphe, Sommet, Successeur)
├── graphe.c                ← charger_graphe(), liberer_graphe()
├── algorithmes.h           ← déclarations des fonctions algorithmiques
├── algorithmes.c           ← calcul_niveaux(), tri_niveaux(),
│                              calculer_dates_au_plus_tot(),
│                              calculer_dates_au_plus_tard()
├── export.c                ← exporter_resultats()
├── instances/
│   ├── sondage.txt         ← exemple du sujet        (9 sommets,  valeur optimale : 43)
│   ├── ordo30.txt          ← instance de test         (30 sommets, valeur optimale : 54)
│   ├── ordo120.txt         ← instance moyenne         (120 sommets, valeur optimale : 95)
│   └── ordo300000.txt      ← grande instance          (300 000 sommets, valeur optimale : 1 350 000)
└── results.txt             ← fichier de sortie généré automatiquement à l'exécution
```

> **Format des fichiers d'entrée** : format DIMACS/PERT.
> - `c` : ligne de commentaire
> - `p N` : nombre de sommets
> - `v ID DUREE` : déclaration d'un sommet avec sa durée
> - `a SRC DEST` : arc de précédence (SRC doit être terminé avant DEST)

---

## Compilation

Depuis la racine du projet :

```bash
gcc -Wall -o ordonnancement main.c graphe.c algorithmes.c export.c
```

Avec optimisation (recommandé pour les grandes instances) :

```bash
gcc -Wall -O2 -o ordonnancement main.c graphe.c algorithmes.c export.c
```

---

## Exécution

```bash
./ordonnancement < instances/sondage.txt
```

Le programme lit le fichier via l'entrée standard et écrit les résultats dans `results.txt`.

Pour mesurer le temps d'exécution :

```bash
time ./ordonnancement < instances/ordo300000.txt
```

---

## Format du fichier results.txt

```
Duree minimale du projet : 43
Nombre de sommets        : 9
Nombre d'arcs            : 12
Nombre de taches critiques : 8

Sommet | Debut_tot | Fin_tot | Debut_tard | Fin_tard | Marge | Critique
-------+----------+---------+-----------+---------+-------+---------
Debut  |     0    |    0    |     0     |    0    |   0   |   OUI
  1    |     0    |    5    |     0     |    5    |   0   |   OUI
  2    |     5    |   10    |     5     |   10    |   0   |   OUI
  3    |     5    |   15    |     5     |   15    |   0   |   OUI
  4    |    15    |   23    |    15     |   23    |   0   |   OUI
  5    |    10    |   25    |    10     |   25    |   0   |   OUI
  6    |    23    |   28    |    23     |   28    |   0   |   OUI
  7    |    23    |   43    |    28     |   43    |   5   |   NON
  8    |    28    |   33    |    28     |   33    |   0   |   OUI
  9    |    33    |   43    |    33     |   43    |   0   |   OUI
Fin    |    43    |   43    |    43     |   43    |   0   |   OUI
```

> Pour les grandes instances (ordo300000), seul le résumé (durée, compteurs, temps) est affiché — les 300 000 lignes de détail ne sont pas écrites pour ne pas produire un fichier de plusieurs gigaoctets.

---

## Résultats obtenus

| Instance      | Sommets   | Arcs | Durée min   | Tâches critiques | Temps (real) |
|---------------|-----------|------|-------------|------------------|--------------|
| sondage       | 9         | 12   | 43          | 8                | < 0.001 s    |
| ordo30        | 30        | —    | 54          | —                | < 0.001 s    |
| ordo120       | 120       | —    | 95          | —                | < 0.001 s    |
| ordo300000    | 300 000   | —    | 1 350 000   | —                | à mesurer    |

> Les cases `—` sont à compléter après exécution sur les instances Moodle avec :
> ```bash
> grep -c "^a" instances/ordo30.txt       # compter les arcs
> grep -c "OUI" results.txt               # compter les tâches critiques
> time ./ordonnancement < instances/ordo30.txt
> ```

---

## Algorithmes implémentés

| Étape | Fonction | Complexité |
|-------|----------|------------|
| Chargement | `charger_graphe()` | O(n + m) |
| Sommets virtuels + degrés entrants | `calcul_niveaux()` | O(n + m) |
| Tri topologique (Kahn) | `tri_niveaux()` | O(n + m) |
| Forward pass | `calculer_dates_au_plus_tot()` | O(n + m) |
| Backward pass | `calculer_dates_au_plus_tard()` | O(n + m) |
| Export résultats | `exporter_resultats()` | O(n) |
| **Total** | | **O(n + m)** |

---

## Amélioration possible

Le tri topologique utilise l'algorithme de Kahn (file d'attente sur les degrés entrants) plutôt que la version par niveaux de l'Annexe B du sujet, ce qui ramène la complexité globale de O(n²) à **O(n + m)** — essentiel pour traiter l'instance ordo300000 en temps raisonnable.
