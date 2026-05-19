/*
 * main.c - Ordonnancement de projets (PERT/CPM)
 * Format d'entrée : DIMACS (c commentaire, p n, v id duree, a src dest)
 *
 * Compilation : gcc -O2 -o ordo main.c
 * Usage       : ./ordo fichier.txt [sortie.txt]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ======================================================================
   1. STRUCTURES DE DONNÉES
   ====================================================================== */

struct succ {
    int id;              /* id du sommet successeur (1-indexé) */
    struct succ *suivant;
};

struct sommet {
    int id;
    int duree;
    struct succ *succs;
    int in_deg;          /* degré entrant (pour tri topologique Kahn) */
    int plustot;
    int plustard;
};

struct graphe {
    int n;
    struct sommet *som;  /* som[i] = tâche d'id (i+1), indexé 0..n-1 */
    int duree_min;
};

/* ======================================================================
   2. UTILITAIRES
   ====================================================================== */

void ajouter_arc(struct graphe *G, int src, int dest) {
    struct succ *s = malloc(sizeof(struct succ));
    s->id = dest;
    s->suivant = G->som[src - 1].succs;
    G->som[src - 1].succs = s;
    G->som[dest - 1].in_deg++;
}

void liberer_graphe(struct graphe *G) {
    for (int i = 0; i < G->n; i++) {
        struct succ *c = G->som[i].succs;
        while (c) { struct succ *t = c; c = c->suivant; free(t); }
    }
    free(G->som);
    free(G);
}

/* ======================================================================
   3. CHARGEMENT DIMACS
   ====================================================================== */

struct graphe *charger_graphe(const char *nom) {
    FILE *f = fopen(nom, "r");
    if (!f) { fprintf(stderr, "Impossible d'ouvrir '%s'\n", nom); return NULL; }

    struct graphe *G = calloc(1, sizeof(struct graphe));
    char ligne[512];

    while (fgets(ligne, sizeof(ligne), f)) {
        if (ligne[0] == 'c') continue;  /* commentaire */

        if (ligne[0] == 'p') {          /* p n */
            sscanf(ligne + 2, "%d", &G->n);
            G->som = calloc(G->n, sizeof(struct sommet));
            for (int i = 0; i < G->n; i++) G->som[i].id = i + 1;
            continue;
        }

        if (ligne[0] == 'v') {          /* v id duree */
            int id, duree;
            sscanf(ligne + 2, "%d %d", &id, &duree);
            G->som[id - 1].duree = duree;
            continue;
        }

        if (ligne[0] == 'a') {          /* a src dest */
            int src, dest;
            sscanf(ligne + 2, "%d %d", &src, &dest);
            ajouter_arc(G, src, dest);
            continue;
        }
    }

    fclose(f);
    return G;
}

/* ======================================================================
   4. TRI TOPOLOGIQUE (KAHN BFS) — O(n + m)
   ====================================================================== */
/*
 * Retourne 1 si succès, 0 si cycle.
 * Remplit 'ordre' avec les indices (0-indexés) dans l'ordre topologique.
 */
int tri_topologique(struct graphe *G, int *ordre) {
    int n = G->n;
    int *deg  = malloc(n * sizeof(int));
    int *file = malloc(n * sizeof(int));
    int tete = 0, queue = 0, p = 0;

    for (int i = 0; i < n; i++) deg[i] = G->som[i].in_deg;
    for (int i = 0; i < n; i++) if (deg[i] == 0) file[queue++] = i;

    while (tete < queue) {
        int u = file[tete++];
        ordre[p++] = u;
        struct succ *c = G->som[u].succs;
        while (c) {
            int v = c->id - 1;
            if (--deg[v] == 0) file[queue++] = v;
            c = c->suivant;
        }
    }

    free(deg); free(file);
    return (p == n);
}

/* ======================================================================
   5. FORWARD PASS — dates au plus tôt
   ====================================================================== */

void forward_pass(struct graphe *G, int *ordre) {
    for (int i = 0; i < G->n; i++) G->som[i].plustot = 0;

    for (int k = 0; k < G->n; k++) {
        int u = ordre[k];
        int fin_u = G->som[u].plustot + G->som[u].duree;
        struct succ *c = G->som[u].succs;
        while (c) {
            int v = c->id - 1;
            if (fin_u > G->som[v].plustot) G->som[v].plustot = fin_u;
            c = c->suivant;
        }
    }

    /* Durée minimale = max(plustot[i] + duree[i]) */
    int max = 0;
    for (int i = 0; i < G->n; i++) {
        int fin = G->som[i].plustot + G->som[i].duree;
        if (fin > max) max = fin;
    }
    G->duree_min = max;
}

/* ======================================================================
   6. BACKWARD PASS — dates au plus tard
   ====================================================================== */

void backward_pass(struct graphe *G, int *ordre) {
    for (int i = 0; i < G->n; i++) G->som[i].plustard = G->duree_min;

    for (int k = G->n - 1; k >= 0; k--) {
        int u = ordre[k];
        struct succ *c = G->som[u].succs;

        if (!c) {
            /* Sommet puits : doit finir exactement à duree_min */
            G->som[u].plustard = G->duree_min - G->som[u].duree;
        } else {
            int min_tard = G->duree_min;
            while (c) {
                int v = c->id - 1;
                if (G->som[v].plustard < min_tard) min_tard = G->som[v].plustard;
                c = c->suivant;
            }
            G->som[u].plustard = min_tard - G->som[u].duree;
        }
    }
}

/* ======================================================================
   7. EXPORT RÉSULTATS
   ====================================================================== */

void exporter_resultats(struct graphe *G, const char *nom) {
    FILE *f = fopen(nom, "w");
    if (!f) { fprintf(stderr, "Impossible de créer '%s'\n", nom); return; }

    fprintf(f, "DUREE MINIMALE DU PROJET : %d\n\n", G->duree_min);
    fprintf(f, "%-8s %-8s %-10s %-12s %-8s %s\n",
            "Tache","Duree","PlusTot","PlusTard","Marge","Critique");
    fprintf(f, "-----------------------------------------------------------\n");

    int nb_crit = 0;
    for (int i = 0; i < G->n; i++) {
        int marge = G->som[i].plustard - G->som[i].plustot;
        if (marge == 0) nb_crit++;
        fprintf(f, "%-8d %-8d %-10d %-12d %-8d %s\n",
                G->som[i].id, G->som[i].duree,
                G->som[i].plustot, G->som[i].plustard,
                marge, marge == 0 ? "OUI" : "NON");
    }
    fprintf(f, "\nNombre de taches critiques : %d / %d\n", nb_crit, G->n);
    fclose(f);
    printf("   -> Resultats exportes dans '%s'\n", nom);
}

/* ======================================================================
   8. MAIN
   ====================================================================== */

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s fichier.txt [sortie.txt]\n", argv[0]);
        return 1;
    }
    const char *entree = argv[1];
    const char *sortie = (argc >= 3) ? argv[2] : "results.txt";

    printf("=== Ordonnancement de projets ===\n");
    printf("Fichier entree : %s\n\n", entree);

    printf("1. Chargement...\n");
    struct graphe *G = charger_graphe(entree);
    if (!G) return 1;
    printf("   %d sommets charges.\n", G->n);

    int *ordre = malloc(G->n * sizeof(int));

    printf("2. Tri topologique (Kahn BFS)...\n");
    if (!tri_topologique(G, ordre)) {
        fprintf(stderr, "Erreur : cycle dans le graphe !\n");
        free(ordre); liberer_graphe(G); return 1;
    }

    printf("3. Forward pass (dates au plus tot)...\n");
    forward_pass(G, ordre);
    printf("   Duree minimale : %d\n", G->duree_min);

    printf("4. Backward pass (dates au plus tard)...\n");
    backward_pass(G, ordre);

    printf("5. Export...\n");
    exporter_resultats(G, sortie);

    free(ordre);
    liberer_graphe(G);
    printf("\n=== TERMINE ===\n");
    return 0;
}
