#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ======================================================================
// 1. STRUCTURES DE DONNÉES
// ======================================================================

struct succ {
    int ind_succ;               // Indice du sommet successeur dans le tableau
    struct succ *suivant;       // Pointeur vers le successeur suivant
};

struct sommet {
    char nom[5];                // Nom pour l'affichage (ex: "D", "T1")
    int id_som;                 // Identifiant du sommet (son indice)
    int duree;                  // Durée de la tâche
    struct succ *successeur;    // Tête de la liste chaînée des successeurs
    int plustot;                // Date de début au plus tôt
    int plustard;               // Date de début au plus tard
};

struct graphe {
    int n;                      // Nombre total de sommets
    struct sommet *som;         // Tableau dynamique de n sommets
    int duree_min_proj;         // Durée minimale du projet
};

// ======================================================================
// 2. FONCTIONS DE GESTION DU GRAPHE ET MÉMOIRE
// ======================================================================

void ajouter_successeur(struct graphe* G, int source, int destination) {
    struct succ* nouveau = malloc(sizeof(struct succ));
    nouveau->ind_succ = destination;
    nouveau->suivant = G->som[source].successeur;
    G->som[source].successeur = nouveau;
}

struct graphe* charger_graphe(char* nom_fichier) {
    FILE* fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : Impossible d'ouvrir le fichier %s\n", nom_fichier);
        return NULL;
    }

    struct graphe* G = malloc(sizeof(struct graphe));
    int nb_arcs;

    // Lecture du nombre de sommets et d'arcs
    if (fscanf(fichier, "%d %d", &G->n, &nb_arcs) != 2) {
        fclose(fichier);
        free(G);
        return NULL;
    }

    G->som = malloc(G->n * sizeof(struct sommet));

    // Initialisation des sommets
    for (int i = 0; i < G->n; i++) {
        fscanf(fichier, "%d %d %s", &G->som[i].id_som, &G->som[i].duree, G->som[i].nom);
        G->som[i].successeur = NULL;
        G->som[i].plustot = 0;
        G->som[i].plustard = 0;
    }

    // Lecture des arcs
    for (int i = 0; i < nb_arcs; i++) {
        int src, dest;
        fscanf(fichier, "%d %d", &src, &dest);
        ajouter_successeur(G, src, dest);
    }

    fclose(fichier);
    return G;
}

void liberer_graphe(struct graphe* G) {
    for (int i = 0; i < G->n; i++) {
        struct succ* cour = G->som[i].successeur;
        while (cour != NULL) {
            struct succ* temp = cour;
            cour = cour->suivant;
            free(temp);
        }
    }
    free(G->som);
    free(G);
}

// ======================================================================
// 3. ALGORITHMES DE L'ANNEXE B (MÉTHODE PAR NIVEAUX)
// ======================================================================

// Procédure niveau de l'annexe (Adaptée sans structure prédécesseur dédiée)
void calculer_niveaux(struct graphe* G, int* N) {
    // Pour i de 1 à n faire N[i] <- 0
    for (int i = 0; i < G->n; i++) {
        N[i] = 0;
    }

    int change = 1; // Booléen change <- 1

    // Tant que change faire
    while (change) {
        change = 0; // change <- 0

        // Pour i de 1 à n faire
        for (int i = 0; i < G->n; i++) {

            // Pour j parcourant les prédécesseurs de i faire
            // (On cherche tous les sommets j qui ont i comme successeur)
            for (int j = 0; j < G->n; j++) {
                struct succ* cour = G->som[j].successeur;
                while (cour != NULL) {
                    if (cour->ind_succ == i) {
                        // j est un prédécesseur de i
                        // Si N[i] < N[j] + 1 Alors
                        if (N[i] < N[j] + 1) {
                            N[i] = N[j] + 1; // N[i] <- N[j] + 1
                            change = 1;      // change <- 1
                        }
                    }
                    cour = cour->suivant;
                }
            }

        }
    }
}

// Procédure tri de l'annexe
void trier_par_niveaux(int* N, int n, int* S) {
    int p = 0;   // p <- 0
    int niv = 0; // niv <- 0

    // Tant que p < n faire
    while (p < n) {
        // Pour i de 1 à n faire
        for (int i = 0; i < n; i++) {
            // Si N[i] = niv Alors
            if (N[i] == niv) {
                S[p] = i;  // S[p] <- i
                p = p + 1; // p <- p + 1
            }
        }
        niv = niv + 1; // niv <- niv + 1
    }
}

// ======================================================================
// 4. ALGORITHMES D'ORDONNANCEMENT (DATES ET MARGES)
// ======================================================================

void calculer_dates_au_plus_tot(struct graphe* G, int* ordre_traitement) {
    for (int i = 0; i < G->n; i++) {
        G->som[i].plustot = 0;
    }

    // Parcours vers l'avant en suivant le vecteur d'ordre S
    for (int k = 0; k < G->n; k++) {
        int u = ordre_traitement[k];
        struct succ* cour = G->som[u].successeur;

        while (cour != NULL) {
            int v = cour->ind_succ;
            int nouvelle_date = G->som[u].plustot + G->som[u].duree;
            if (nouvelle_date > G->som[v].plustot) {
                G->som[v].plustot = nouvelle_date;
            }
            cour = cour->suivant;
        }
    }

    // Détermination de la durée minimale du projet
    int max_duree = 0;
    for (int i = 0; i < G->n; i++) {
        int fin_tache = G->som[i].plustot + G->som[i].duree;
        if (fin_tache > max_duree) {
            max_duree = fin_tache;
        }
    }
    G->duree_min_proj = max_duree;
}

void calculer_dates_au_plus_tard(struct graphe* G, int* ordre_traitement) {
    for (int i = 0; i < G->n; i++) {
        G->som[i].plustard = G->duree_min_proj;
    }

    // Parcours vers l'arrière en remontant le vecteur d'ordre S (à l'envers)
    for (int k = G->n - 1; k >= 0; k--) {
        int u = ordre_traitement[k];
        struct succ* cour = G->som[u].successeur;

        if (cour == NULL) {
            G->som[u].plustard = G->duree_min_proj - G->som[u].duree;
        } else {
            int min_tard = G->duree_min_proj;
            while (cour != NULL) {
                int v = cour->ind_succ;
                if (G->som[v].plustard < min_tard) {
                    min_tard = G->som[v].plustard;
                }
                cour = cour->suivant;
            }
            G->som[u].plustard = min_tard - G->som[u].duree;
        }
    }
}

void exporter_resultats(struct graphe* G, char* nom_fichier_sortie) {
    FILE* fichier = fopen(nom_fichier_sortie, "w");
    if (fichier == NULL) {
        printf("Erreur : Impossible de creer le fichier de sortie.\n");
        return;
    }

    fprintf(fichier, "DUREE MINIMALE DU PROJET : %d\n\n", G->duree_min_proj);
    fprintf(fichier, "Tache\tDuree\tPlusTot\tPlusTard\tMarge\tCritique\n");
    fprintf(fichier, "---------------------------------------------------------\n");

    for (int i = 0; i < G->n; i++) {
        int marge = G->som[i].plustard - G->som[i].plustot;
        char* est_critique = (marge == 0) ? "OUI" : "NON";

        fprintf(fichier, "%s\t%d\t%d\t%d\t\t%d\t%s\n",
                G->som[i].nom, G->som[i].duree,
                G->som[i].plustot, G->som[i].plustard,
                marge, est_critique);
    }

    fclose(fichier);
}

// ======================================================================
// 5. PROGRAMME PRINCIPAL (MAIN)
// ======================================================================

int main() {
    // 1. LECTURE DU FICHIER DIMACS
    printf("1. Lecture du fichier probleme.txt...\n");
    struct graphe* G = charger_graphe("probleme.txt");
    if (G == NULL) {
        printf("Erreur lors du chargement. Arret.\n");
        return 1;
    }

    // Allocation des tableaux intermédiaires
    int* N = malloc(G->n * sizeof(int));              // Tableau des niveaux (N de l'annexe)
    int* ordre_traitement = malloc(G->n * sizeof(int)); // Tableau trié (S de l'annexe)

    if (N == NULL || ordre_traitement == NULL) {
        printf("Erreur d'allocation memoire.\n");
        liberer_graphe(G);
        return 1;
    }

    // 2. ALGORITHME 1 : CALCUL DES NIVEAUX
    printf("2. Execution de la procedure niveau (Annexe)...\n");
    calculer_niveaux(G, N);

    // 3. ALGORITHME 2 : TRI PAR NIVEAUX
    printf("3. Execution de la procedure tri (Annexe) -> Remplissage de S...\n");
    trier_par_niveaux(N, G->n, ordre_traitement);

    // 4. ALGORITHME 3 : DATES AU PLUS TÔT (Forward pass)
    printf("4. Calcul des dates au plus tot...\n");
    calculer_dates_au_plus_tot(G, ordre_traitement);

    // 5. ALGORITHME 4 : DATES AU PLUS TARD (Backward pass)
    printf("5. Calcul des dates au plus tard...\n");
    calculer_dates_au_plus_tard(G, ordre_traitement);

    // 6. ALGORITHME 5 & ÉCRITURE DU FICHIER
    printf("6. Exportation des resultats vers results.txt...\n");
    exporter_resultats(G, "results.txt");

    // Nettoyage de la mémoire
    free(N);
    free(ordre_traitement);
    liberer_graphe(G);

    printf("\n--- ORDONNANCEMENT TERMINE AVEC SUCCES ---\n");
    return 0;
}
