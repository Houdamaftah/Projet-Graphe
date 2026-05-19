#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ordonnancement.h"


// Fonction d'aide pour ajouter un arc orienté de src_idx vers dest_idx
void ajouter_arc(struct graphe* G, int src_id, int dest_id) {
     struct succ* nouveau = malloc(sizeof(struct succ));
    
     nouveau->ind_succ = dest_id;
     nouveau->suivant = G->som[src_id].successeur; // Insertion en tête de liste
     G->som[src_id].successeur = nouveau;
}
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
            ajouter_arc_interne(G, debut_id, i);
            G->som[i].degre_entrant = G->som[i].degre_entrant+1; // Elle a maintenant 'Début' comme prédécesseur
        }
        
        // Si la tâche n'a pas de successeur ALORS elle est reliée à la Fin
        if (G->som[i].successeur == NULL) {
            ajouter_arc_interne(G, i, fin_id);
            G->som[fin_id].degre_entrant =  G->som[fin_id].degre_entrant+1 ; // 'Fin' possède alors un prédécesseur
        }
    }






void tri_niveaux(struct graphe* G, int* ordre_traitement) {
    
    // Tableau pour créer une file d'attente
    int* f = malloc((G->n + 2) * sizeof(int));
    

    int tete = 0;// tete et queue sont deux compteurs pour gérer la file d'attente f
    int queue = 0; // tete gere la sortie et queue gere l'entrée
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

    free(file);

}


}