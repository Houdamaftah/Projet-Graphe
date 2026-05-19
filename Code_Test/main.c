#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordonnancement.h"

int main(int argc, char *argv[]) {
    // Vérification que l'utilisateur a bien fourni une instance de test au lancement
    if (argc != 2) {
        printf("Usage : %s <fichier_instance_dimacs>\n", argv[0]);
        return 1;
    }

    // Déclenchement du chronomètre CPU
    clock_t debut_cpu = clock();

    // 1. Chargement et parsing de l'instance DIMACS
    printf("1. Chargement du fichier %s...\n", argv[1]);
    struct graphe* G = charger_graphe(argv[1]);
    if (G == NULL) {
        return 1; // Arrêt en cas d'erreur de lecture
    }

    // Allocation du tableau ordonné (S dans l'annexe) pour stocker le tri par niveaux
    int* ordre_traitement = malloc((G->n + 2) * sizeof(int));
    if (ordre_traitement == NULL) {
        printf("Erreur d'allocation pour le tableau de tri.\n");
        liberer_graphe(G);
        return 1;
    }

    // 2. Établissement des liaisons virtuelles Début/Fin et calculs préparatoires
    printf("2. Calcul des niveaux et preparation des sommets virtuels...\n");
    calcul_niveaux(G);

    // 3. Ordonnancement des tâches
    printf("3. Tri par niveaux (Topologique)...\n");
    tri_niveaux(G, ordre_traitement);

    // 4. Exécution des passes de calculs temporels
    printf("4. Calcul des dates au plus tot...\n");
    calculer_dates_au_plus_tot(G, ordre_traitement);

    printf("5. Calcul des dates au plus tard...\n");
    calculer_dates_au_plus_tard(G, ordre_traitement);

    // 6. Génération du fichier de synthèse de sortie
    printf("6. Exportation vers le fichier results.txt...\n");
    exporter_resultats(G, "results.txt");

    // Calcul de la performance de l'algorithme
    clock_t fin_cpu = clock();
    double temps_cpu = ((double)(fin_cpu - debut_cpu)) / CLOCKS_PER_SEC;

    // Affichage des informations de synthèse dans la console
    printf("\n--- COMPTE-RENDU D'EXECUTION ---\n");
    printf("Duree minimale globale du projet : %d unites de temps.\n", G->duree_min_proj);
    printf("Temps d'execution de l'algorithme : %f secondes.\n", temps_cpu);
    printf("--------------------------------\n");

    // Libération complète pour éviter les fuites de mémoire (Valgrind OK)
    free(ordre_traitement);
    liberer_graphe(G);

    return 0;
}
