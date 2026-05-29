#ifndef ORDONNANCEMENT_H
#define ORDONNANCEMENT_H

#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_SIZE 256

// Struct représentant un élément de la liste chaînée des successeurs
struct succ {
    int ind_succ;               // Indice de la tâche suivante dans le tableau som[]
    struct succ *suivant;       // Pointeur vers le maillon suivant de la liste
};

// Struct représentant une tâche (un sommet du graphe)
struct sommet {
    int id_som;                 // ID réel (0 pour Début, 1 à n pour les tâches, n+1 pour Fin)
    int duree;                  // Durée d'exécution de la tâche
    struct succ *successeur;    // Tête de la liste chaînée des successeurs
    int degre_entrant;          // Nombre de tâches qui doivent se terminer avant celle-ci
    int plustot;                // Date de début au plus tôt
    int plustard;               // Date de début au plus tard
};

// Struct représentant le projet global (le graphe)
struct graphe {
    int n;                      // Nombre de tâches initiales du fichier (sans Début et Fin)
    struct sommet *som;         // Tableau dynamique de taille n + 2 (indices de 0 à n+1)
    int duree_min_proj;         // Durée totale minimale calculée pour le projet
};

// --- PROTOTYPES DES FONCTIONS ---

// Charge le fichier DIMACS et alloue le tableau de taille n+2
struct graphe* charger_graphe(char* nom_fichier);

// Libère toute la mémoire allouée dynamiquement (listes chaînées et tableaux)
void liberer_graphe(struct graphe* G);

// Calcule les degrés entrants et connecte Début (indice 0) et Fin (indice n+1)
void calcul_niveaux(struct graphe* G);

// Effectue l'ordonnancement topologique complet et remplit le tableau ordre_traitement
void tri_niveaux(struct graphe* G, int* ordre_traitement);

// Calcule les dates au plus tôt (Forward Pass)
void calculer_dates_au_plus_tot(struct graphe* G, int* ordre_traitement);

// Calcule les dates au plus tard (Backward Pass)
void calculer_dates_au_plus_tard(struct graphe* G, int* ordre_traitement);

// Écrit les plannings et les marges dans le fichier "results.txt"
void exporter_resultats(struct graphe* G, char* nom_fichier_sortie);

#endif // ORDONNANCEMENT_H
