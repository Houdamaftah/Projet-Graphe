#include "ordonnancement.h"
#include <string.h>


// ============================================================================
// 1. CHARGEMENT DU GRAPHE AU FORMAT DIMACS
// ============================================================================

struct graphe* charger_graphe(char* nom_fichier) {
    // ouverture du fichier
    FILE* fp = fopen(nom_fichier, "r");
    if (fp == NULL) {
        fprintf(stderr, "%s non accessible\n", nom_fichier);
        return NULL;
    }
    // allocation de la structure principale
    struct graphe* G = malloc(sizeof(struct graphe));
    if (G == NULL) {
        fclose(fp);
        return NULL;
    }

    G->duree_min_proj = 0;          // initialisation de la durée minimale
    char type;                      // type de ligne 'c' , 'p' , 'v' , 'a'
    char ligne[MAX_LINE_SIZE];      //buffer pour lire et ignorer les fins de ligne

    // Lecture du fichier caractère par caractère pour identifier le premier caractèrede chaque ligne
    while (fscanf(fp, " %c", &type) == 1) {
        if (type == 'c') {
            // Ligne de commentaire : on l'ignore complètement
            fgets(ligne, MAX_LINE_SIZE, fp);
        }
        else if (type == 'p') {
            // Ligne de paramètre 'p n' : n  le nombre de tâches réelles sans compter début et fin
            fscanf(fp, "%d", &G->n);

            // Allocation de (n + 2) sommets
            // indice 0 : sommet "Début"
            // indices 1 à n : les tâches réelles
            // indice n+1 : sommet "Fin"

            G->som = malloc((G->n + 2) * sizeof(struct sommet));
            if (G->som == NULL) {
                free(G);
                fclose(fp);
                return NULL;
            }

            // Initialisation par défaut de TOUS les sommets du tableau
            for (int i = 0; i <= G->n + 1; i++) {
                G->som[i].id_som = i;       //  l'identifiant est l'indice lui meme
                G->som[i].duree = 0;        // Début et Fin ont une durée de 0
                G->som[i].successeur = NULL; // liste de success vide
                G->som[i].degre_entrant = 0; //compteur pour le tri
                G->som[i].plustot = 0;       // date au plus tot initialement 0
                G->som[i].plustard = 0;      // date au plus tard initialement 0
            }
        }
        else if (type == 'v') {
            // Ligne de sommet : fournit l'ID de la tâche et sa durée
            int id, duree;
            fscanf(fp, "%d %d", &id, &duree);
            fgets(ligne, MAX_LINE_SIZE, fp); // On ignore la fin de ligne (nom éventuel)

            G->som[id].duree = duree; // Stockage direct à l'indice égal à l'ID
        }
        else if (type == 'a') {
            // Ligne d'arc : donne la contrainte de précédence (prédécesseur -> successeur)
            int pred, succ;
            fscanf(fp, "%d %d", &pred, &succ);

        // Fonction qui construit la liste chaînée des successeurs
            ajouter_arc(G, pred, succ);
        }
    }

    fclose(fp);
    return G;
}




























// ============================================================================
// 5. CALCUL DES DATES AU PLUS TÔT (FORWARD PASS)
// ============================================================================
void calculer_dates_au_plus_tot(struct graphe* G, int* ordre_traitement) {
    int total_sommets = G->n + 2;

    // La tâche Début commence  à la date 0
    G->som[0].plustot = 0;
    // Parcours de l'ordre topologique (les sommets sont déjà triés )
    for (int i = 0; i < total_sommets; i++) {
        int u = ordre_traitement[i];        // Sommet courant dans l'ordre
        int fin_u = G->som[u].plustot + G->som[u].duree;     // Date de fin de u

        // Pour chaque successeur v de u
        struct succ* cour = G->som[u].successeur;
        while (cour != NULL) {
            int v = cour->ind_succ;

            // v ne peut commencer qu'après la fin de TOUS ses prédécesseurs
            // On prend donc le maximum des dates de fin des prédécesseurs

            if (fin_u > G->som[v].plustot) {
                G->som[v].plustot = fin_u;
            }
            cour = cour->suivant;
        }
    }

    // La durée minimale du projet est la date de début au plus tôt du sommet Fin
    G->duree_min_proj = G->som[G->n + 1].plustot;
}

// ============================================================================
// 6. CALCUL DES DATES AU PLUS TARD (BACKWARD PASS)
// ============================================================================

void calculer_dates_au_plus_tard(struct graphe* G, int* ordre_traitement) {
    int total_sommets = G->n + 2;
    int fin_idx = G->n + 1;     // Indice du sommet Fin

    // Initialisation : chaque tâche pourrait au pire finir à la fin du projet
    // donc début au plus tard = durée_min_projet - sa propre durée
    for (int i = 0; i < total_sommets; i++) {
        G->som[i].plustard = G->duree_min_proj - G->som[i].duree;
    }
    // Le sommet Fin doit  se terminer exactement à la durée du projet
    G->som[fin_idx].plustard = G->duree_min_proj;

    // Parcours de l'ordre topologique à l'envers (de la fin vers le début)
    for (int i = total_sommets - 1; i >= 0; i--) {
        int u = ordre_traitement[i];

        struct succ* cour = G->som[u].successeur;
        while (cour != NULL) {
            int v = cour->ind_succ;
            // u doit finir au plus tard avant que v ne commence au plus tard
            // La date de début au plus tard de u est donc :
            // début_tard(u) = min(début_tard(v) - duree(u)) sur tous les successeurs v
            int limite = G->som[v].plustard - G->som[u].duree;
            if (limite < G->som[u].plustard) {
                G->som[u].plustard = limite;
            }
            cour = cour->suivant;
        }
    }
}



// 7. EXPORTATION DES RÉSULTATS
void exporter_resultats(struct graphe* G, char* nom_fichier_sortie) {
    FILE* fichier = fopen(nom_fichier_sortie, "w");
    if (fichier == NULL) {
        printf("Erreur : Impossible de creer le fichier de sortie.\n");
        return;
    }

    // Écriture de la durée minimale en haut du fichier
    fprintf(fichier, "DUREE MINIMALE DU PROJET : %d\n\n", G->duree_min_proj);

    // En-tête des colonnes (les chiffres comme %-10s créent des colonnes de largeur fixe)
    fprintf(fichier, "%-12s %-8s %-10s %-10s %-8s %-10s\n",
            "Tache", "Duree", "PlusTot", "PlusTard", "Marge", "Critique");
    fprintf(fichier, "------------------------------------------------------------\n");

    // 1. Affichage du sommet Début
    int marge_deb = G->som[0].plustard - G->som[0].plustot;
    fprintf(fichier, "%-12s %-8d %-10d %-10d %-8d %-10s\n",
            "Debut", G->som[0].duree, G->som[0].plustot, G->som[0].plustard,
            marge_deb, (marge_deb == 0) ? "OUI" : "NON");

    // 2. Affichage des vraies tâches (de 1 à n)
    for (int i = 1; i <= G->n; i++) {
        int marge = G->som[i].plustard - G->som[i].plustot;

        // On crée le nom "T1", "T2" à la volée
        char nom_tache[16];
        sprintf(nom_tache, "T%d", G->som[i].id_som);

        // Écriture de la ligne avec le même alignement strict
        fprintf(fichier, "%-12s %-8d %-10d %-10d %-8d %-10s\n",
                nom_tache, G->som[i].duree, G->som[i].plustot, G->som[i].plustard,
                marge, (marge == 0) ? "OUI" : "NON");
    }

    // 3. Affichage du sommet  Fin
    int fin_idx = G->n + 1;
    int marge_fin = G->som[fin_idx].plustard - G->som[fin_idx].plustot;
    fprintf(fichier, "%-12s %-8d %-10d %-10d %-8d %-10s\n",
            "Fin", G->som[fin_idx].duree, G->som[fin_idx].plustot, G->som[fin_idx].plustard,
            marge_fin, (marge_fin == 0) ? "OUI" : "NON");

    fclose(fichier);
}
