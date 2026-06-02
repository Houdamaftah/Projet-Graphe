# Projet tutoré — Ordonnancement de projets
**IS^IA3 — Graphes pour l'optimisation — 2025–2026**
Binôme : LARIF Abdellah & MAFTAH Houda — Tuteur : M. JANOT Stéphane

---

## Contenu de l'archive

```
projet_ordonnancement/
├── README.md               ← ce fichier
├── Makefile                ← compilation automatique
├── main.c                  ← point d'entrée du programme
├── ordonnancement.c        ← toutes les fonctions algorithmiques + export
├── ordonnancement.h        ← structures de données et prototypes
├── Sondage.txt             ← exemple du sujet          (9 tâches,  durée optimale : 43)
├── ordo30.txt              ← instance de test          (30 tâches, durée optimale : 54)
└── ordo120.txt             ← instance moyenne          (120 tâches, durée optimale : 95)
```

> **Format des fichiers d'entrée** : format DIMACS/PERT.
> - `c` : ligne de commentaire (ignorée)
> - `p N` : nombre de tâches réelles (sans Début ni Fin)
> - `v ID DUREE` : déclaration d'une tâche avec son identifiant et sa durée
> - `a SRC DEST` : contrainte de précédence (SRC doit être terminée avant DEST)

---

## Compilation

### Avec le Makefile

```bash
make
```

Pour recompiler :

```bash
make clean && make
```

### Sans le Makefile

```bash
gcc -o ord main.c ordonnancement.c
```

---

## Exécution

Le programme lit le fichier via l'entrée standard et écrit les résultats dans `results.txt` :

```bash
./ord < Sondage.txt
./ord < ordo30.txt
./ord < ordo120.txt
```

Pour mesurer le temps d'exécution :

```bash
time ./ord < ordo120.txt
```

---

## Format du fichier results.txt

```
DUREE MINIMALE DU PROJET : 43

Tache        Duree    PlusTot    PlusTard   Marge    Critique
Debut        0        0          0          0        OUI
T1           5        0          0          0        OUI
T2           5        5          8          3        NON
...
Fin          0        43         43         0        OUI
```

- Ligne 1 : durée minimale du projet
- Colonnes : nom de la tâche, durée, date au plus tôt, date au plus tard, marge, statut critique (OUI/NON)
- Seules les 20 premières tâches réelles sont affichées pour les grandes instances

---

## Résultats obtenus

| Instance      | Nb tâches | Nb arcs | Durée min   | Tâches critiques | Temps (real) |
|---------------|-----------|---------|-------------|------------------|--------------|
| Sondage       | 9         | 12      | 43          | 6                | < 0.001 s    |
| ordo30        | 30        | 62      | 54          | 8                | < 0.001 s    |
| ordo120       | 120       | 214     | 95          | 6 (sur 20 aff.)  | < 0.001 s    |
| ordo300000    | 300 000   | 419 999 | 1 350 000   | — (20 aff.)      | ~0.193 s     |

> Pour compter les arcs et tâches critiques :
> ```bash
> grep -c "^a" ordo30.txt       # nombre d'arcs
> grep -c "OUI" results.txt     # nombre de tâches critiques affichées
> ```

---

## Algorithmes implémentés

| Étape | Fonction | Complexité |
|-------|----------|------------|
| Chargement du graphe | `charger_graphe()` | O(n + m) |
| Connexion Début/Fin + degrés entrants | `calcul_niveaux()` | O(n + m) |
| Tri topologique  | `tri_niveaux()` | O(n + m) |
| Dates au plus tôt  | `calculer_dates_au_plus_tot()` | O(n + m) |
| Dates au plus tard | `calculer_dates_au_plus_tard()` | O(n + m) |
| Export résultats | `exporter_resultats()` | O(n) |
| **Total** | | **O(n + m)** |
