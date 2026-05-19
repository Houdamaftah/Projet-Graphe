struct graphe* charger_graphe_dimacs(char* nom_fichier) {
    FILE* fp = fopen(nom_fichier, "r");
    if (fp == NULL) return NULL;

    struct graphe* G = malloc(sizeof(struct graphe));
    char type;
    char ligne[MAX_LINE_SIZE];

    while (fscanf(fp, " %c", &type) == 1) {
        if (type == 'c') {
            fgets(ligne, MAX_LINE_SIZE, fp);
        }
        else if (type == 'p') {
            fscanf(fp, "%d", &G->n);
            // On alloue n + 2 sommets (de 0 à n+1)
            G->som = malloc((G->n + 2) * sizeof(struct sommet));

            // Initialisation de TOUS les sommets (y compris 0 et n+1)
            for (int i = 0; i <= G->n + 1; i++) {
                G->som[i].id_som = i;
                G->som[i].duree = 0; // Début (0) et Fin (n+1) auront une durée de 0
                G->som[i].successeur = NULL;
                G->som[i].degre_entrant = 0;
                G->som[i].plustot = 0;
                G->som[i].plustard = 0;
            }
        }
        else if (type == 'v') {
            int num_noeud, duree;
            fscanf(fp, "%d %d", &num_noeud, &duree);
            fgets(ligne, MAX_LINE_SIZE, fp);
            G->som[num_noeud].duree = duree; // Indice direct grâce au décalage
        }
        else if (type == 'a') {
            int src, dest;
            fscanf(fp, "%d %d", &src, &dest);
            // On ajoute l'arc directement sans soustraire 1
            ajouter_successeur(G, src, dest);
        }
    }
    fclose(fp);

    // --- CONNEXION DES SOMMETS VIRTUELS ---
    int debut_idx = 0;
    int fin_idx = G->n + 1;

    for (int i = 1; i <= G->n; i++) {
        // Si aucun prédécesseur -> connecté au Début
        if (G->som[i].degre_entrant == 0) {
            ajouter_successeur(G, debut_idx, i);
        }
        // Si aucun successeur -> connecté à la Fin
        if (G->som[i].successeur == NULL) {
            ajouter_successeur(G, i, fin_idx);
        }
    }

    return G;
}
