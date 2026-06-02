#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ordonnancement.h"

// ============================================================================
// Ajoute un arc orienté de src_id vers dest_id dans la liste des successeurs
// ============================================================================
void ajouter_arc(struct graphe* G, int src_id, int dest_id) {
     struct succ* nouveau = malloc(sizeof(struct succ));
     if (nouveau == NULL) {
        fprintf(stderr, "Erreur d'allocation memoire pour l'arc.\n");
        return;
    }
    //insertion en tête de liste chaînée des successeursde src_id
     nouveau->ind_succ = dest_id;
     nouveau->suivant = G->som[src_id].successeur; // Insertion en tête de liste
     G->som[src_id].successeur = nouveau;
}

// ============================================================================
//  CHARGEMENT DU GRAPHE AU FORMAT DIMACS
// ============================================================================

struct graphe* charger_graphe(char* nom_fichier) {
    // ouverture du fichier
    FILE* fp = stdin;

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

    return G;
}

// ============================================================================
// Libère toute la mémoire allouée pour le graphe
// ============================================================================

void liberer_graphe(struct graphe* G){
    if (G == NULL) return;
     // Libération de chaque liste chaînée de successeurs
     for (int i = 0; i <= G->n + 1; i++) {
         struct succ* cour = G->som[i].successeur;
         while (cour != NULL) {
             struct succ* temp = cour;
             cour = cour->suivant; // on recupere le successeur suivant avant de liberer
             free(temp); // Libère chaque maillon
         }
     }
     free(G->som); // Libère le tableau de sommets
     free(G);  // Libère le graphe
}


// ============================================================================
// Ajoute les sommets fictifs Début (0) et Fin (n+1) et met à jour les degrés entrants
// ============================================================================
void calcul_niveaux(struct graphe* G) {
    if (G == NULL) return;

    // Calculer les degrés entrants pour toutes les tâches (1 à n) sauf 'Début' et 'Fin'
    for (int i = 1; i <= G->n; i++) {
        struct succ* cour = G->som[i].successeur;
        while (cour != NULL) {
            int v = cour->ind_succ;

            G->som[v].degre_entrant = G->som[v].degre_entrant + 1;
            cour = cour->suivant;
        }
    }
    int debut_id = 0; //indice du 'Début'
    int fin_id = G->n + 1; // indice de 'Fin'

    for (int i = 1; i <= G->n; i++) {
        // Si la tâche n'a pas de contrainte (degré entrant egale à 0) ALORS elle dépend du Début
        if (G->som[i].degre_entrant == 0) {
            ajouter_arc(G, debut_id, i);
            G->som[i].degre_entrant = G->som[i].degre_entrant+1; // Elle a maintenant 'Début' comme prédécesseur
        }
        // Si la tâche n'a pas de successeur ALORS elle est reliée à la Fin
        if (G->som[i].successeur == NULL) {
            ajouter_arc(G, i, fin_id);
            G->som[fin_id].degre_entrant =  G->som[fin_id].degre_entrant+1 ; // 'Fin' possède alors un prédécesseur
        }
    }
}


// ============================================================================
// Tri topologique des sommets (algorithme de Kahn) -> ordre_traitement
// ============================================================================

void tri_niveaux(struct graphe* G, int* ordre_traitement) {

    // Tableau pour créer une file d'attente
    int* f = malloc((G->n + 2) * sizeof(int));
    int tete = 0;// tete et queue sont deux compteurs pour gérer la file d'attente f
    int queue = 0; // tete gère la sortie et queue gere l'entrée
    int nb_traites = 0;
    // Le sommet Début (d'indice 0) n'a aucun prédécesseur donc on commence par ce sommet
    if (G->som[0].degre_entrant == 0) {
        f[queue] = 0;        // On place 0 dans la file
        queue = queue + 1;      // On avance la fin de la file
    }
    // Tant que notre file n'est pas vide (la tête n'a pas rattrapé la queue)
    while (tete < queue) {
        // On récupère le sommet en tête de file
        int u = f[tete];
        tete = tete + 1; // On avance
        // On l'enregistre dans l'ordre d'exécution
        ordre_traitement[nb_traites] = u;
        nb_traites = nb_traites + 1;      // On passe à la case suivante

        // On parcourt tous les sommets v qui dépendent de u
        struct succ* cour = G->som[u].successeur;
        while (cour != NULL) {
            int v = cour->ind_succ;

            // La contrainte venant de u est maintenant levée
            G->som[v].degre_entrant = G->som[v].degre_entrant - 1;

            // Si toutes les contraintes de v sont levées, il est prêt à être planifié
            if (G->som[v].degre_entrant == 0) {
                f[queue] = v;      // On le place dans la file d'attente
                queue = queue + 1;    // On avance la fin de la file
            }
            cour = cour->suivant;
        }
    }
    free(f);
}

// ============================================================================
// 5. CALCUL DES DATES AU PLUS TÔT
// Calcule les dates au plus tôt de chaque sommet par parcours topologique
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
            // v ne peut commencer qu'après la fin de tous ses prédécesseurs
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
// 6. CALCUL DES DATES AU PLUS TARD
// Calcule les dates au plus tard de chaque sommet (parcours inverse)
// ============================================================================

void calculer_dates_au_plus_tard(struct graphe* G, int* ordre_traitement) {
    int total_sommets = G->n + 2;
    int fin_idx = G->n + 1;     // Indice du sommet Fin

    //Initialisation : chaque tâche pourrait au pire finir à la fin du projet
    //donc début au plus tard = durée_min_projet - sa propre durée
    for (int i = 0; i < total_sommets; i++) {
        G->som[i].plustard = G->duree_min_proj - G->som[i].duree;
    }
    //Le sommet Fin doit  se terminer exactement à la durée du projet
    G->som[fin_idx].plustard = G->duree_min_proj;
    //Parcours de l'ordre topologique à l'envers (de la fin vers le début)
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

// ============================================================================
// 7. EXPORTATION DES RÉSULTATS DANS results.txt
// ============================================================================

void exporter_resultats(struct graphe* G, char* nom_fichier_sortie) {
    // ouverture du fichier
    FILE* fichier = fopen(nom_fichier_sortie, "w");
     // vérification que l'ouverture a réussi - on cas d'erreur on affiche un message d'erreur
    if (fichier == NULL) {
        printf("Erreur : Impossible de creer le fichier de sortie.\n");
        return;
    }

    // Écriture de la durée minimale en haut du fichier
    fprintf(fichier, "DUREE MINIMALE DU PROJET : %d\n\n", G->duree_min_proj);

    // écriture de l'en-tête des colonnes du tableau
    fprintf(fichier, "%-12s %-8s %-10s %-10s %-8s %-10s\n",
            "Tache", "Duree", "PlusTot", "PlusTard", "Marge", "Critique");
    //fprintf(fichier, "------------------------------------------------------------\n");

    // 1. Affichage du sommet virtuel Début (Indice 0)
    // Calcul de la marge : différence entre la date au plus tard et la date au plus tôt
    // Pour le sommet Début, normalement plustot = 0 et plustard = 0 donc marge = 0

    int marge_deb = G->som[0].plustard - G->som[0].plustot;
    fprintf(fichier, "%-12s %-8d %-10d %-10d %-8d %-10s\n",
            "Debut",                 //sommet début
            G->som[0].duree,         // Durée du sommet début
            G->som[0].plustot,       // date au plus tot
            G->som[0].plustard,      // date au plus tard
            marge_deb, (marge_deb == 0) ? "OUI" : "NON") ;  // si la tache est critique

    // 2. Affichage des vraies tâches (limité aux 20 premières ou au max disponible)
    int limite = (G->n < 20) ? G->n : 20;
    for (int i = 1; i <= limite; i++) {
        int marge = G->som[i].plustard - G->som[i].plustot;

        //Construction du nom d'affichage à partir de l'id du sommet : Format "T1", "T2"...

        char nom_tache[16];
        sprintf(nom_tache, "T%d", G->som[i].id_som);

        // Écriture alignée dans le fichier
        fprintf(fichier, "%-12s %-8d %-10d %-10d %-8d %-10s\n",
                nom_tache,          // Nom de la tache (col 1)
                G->som[i].duree,    // Durée de la tache (col 2)
                G->som[i].plustot,  // Date au plus tot de la tache (col 3)
                G->som[i].plustard, // Date au plus tard de la tache (col 4)
                marge,              // marge = plustard - plustot (col 5)
                (marge == 0) ? "OUI" : "NON");   // oui si tache critique , non sinon ( col 6)

    }

    // 3. Affichage du sommet virtuel Fin (Indice n + 1)
    int fin_idx = G->n + 1;
    int marge_fin = G->som[fin_idx].plustard - G->som[fin_idx].plustot;
    fprintf(fichier, "%-12s %-8d %-10d %-10d %-8d %-10s\n",
            "Fin", G->som[fin_idx].duree,
            G->som[fin_idx].plustot,
            G->som[fin_idx].plustard,
            marge_fin,
            (marge_fin == 0) ? "OUI" : "NON") ;

    fclose(fichier);
    printf("Fichier '%s' genere avec succes !\n", nom_fichier_sortie);
}
