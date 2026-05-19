#include <stdio.h>
#include <stdlib.h>
#include "ordonnancement.h"

int main(int argc, char *argv[]) {
   
    char* fichier_entree = "probleme.txt";
    char* fichier_sortie = "results.txt";

   
    printf("1. Lecture du fichier %s...\n", fichier_entree);
    
    /* * Fonction : charger_graphe
     * Action   : Lit le fichier DIMACS, alloue le graphe et ses (n+2) sommets.
     * Retourne : Le graphe G rempli.
     */
    struct graphe* G = charger_graphe(fichier_entree);
    if (G == NULL) {
        printf("Erreur : Impossible de charger le graphe. Arret du programme.\n");
        return 1;
    }

    // ========================================================================
    // 2. PRÉPARATION DU GRAPHE (Connexion Début/Fin et Degrés entrants)
    // ========================================================================
    printf("Preparation du graphe (Calcul des niveaux )\n");
    
    /* * Fonction : calcul_niveaux
     * Action   : Calcule les degrés entrants initiaux. Relie les tâches sans 
     * prédécesseur au sommet 'Début' (0) et celles sans successeur à 'Fin'.
     * Retourne : void (modifie le graphe G en mémoire).
     */
    calcul_niveaux(G);

    // Allocation du tableau pour l'ordre de traitement
    // Taille = n tâches réelles + sommet Début + sommet Fin = G->n + 2
    int total_sommets = G->n + 2;
    int* ordre_traitement = malloc(total_sommets * sizeof(int));
    if (ordre_traitement == NULL) {
        printf("Erreur d'allocation memoire pour le tri.\n");
        liberer_graphe(G);
        return 1;
    }

    
    printf("Tri des taches\n");
    
    /* * Fonction : tri_niveaux
     * Action   : Utilise la méthode de la file d'attente pour ordonner les tâches.
     * Retourne : void (remplit le tableau 'ordre_traitement').
     */
    tri_niveaux(G, ordre_traitement);

   
    printf("Calcul des dates au plus tot\n");
    calculer_dates_au_plus_tot(G, ordre_traitement);

    printf("alcul des dates au plus tard \n");
    calculer_dates_au_plus_tard(G, ordre_traitement);

    
    printf("Exportation vers %s \n", fichier_sortie);
    
    /* * Fonction : exporter_resultats
     * Action   : Calcule les marges à la volée et écrit le tableau final.
     * Retourne : void (crée un fichier sur le disque).
     */
    exporter_resultats(G, fichier_sortie);

   
    free(ordre_traitement);
    liberer_graphe(G);

    
    return 0;
}