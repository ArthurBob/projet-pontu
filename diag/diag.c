#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Indispensable pour strcpy
#include <pontu.h>
#include "diag_utils.h" 
#include "../standalone/utils.h"

#define MAX_DESC 10000 // Nombre max de caracteres
#define MAX_CHEMIN 256

int main(int argc, char ** argv){

    // Verification du nombre d'arguments 
    if (argc != 3) {
        fprintf(stderr, "diag <numDiag> <fenrle>\n");
        return 1; // On quitte avec une erreur
    }

    // Récupération des arguments
    int numDiag = atoi(argv[1]); 
    char* strFenrleOriginal = argv[2]; // L'original, intouchable !

    // --- L'ASTUCE ANTI-STRTOK EST ICI ---
    // On crée une copie jetable pour le décodeur
    char strFenrleCopie[500];
    strcpy(strFenrleCopie, strFenrleOriginal);

    // Affichage identique à la version du prof
    printf("Diagramme %d\n", numDiag);
    printf("FENRLE : %s\n", strFenrleOriginal);

    T_Position pos = getPositionInitiale(); 

    // On envoie la COPIE au décodeur pour qu'il la découpe sans détruire l'original
    decoderFENRLE(strFenrleCopie, &pos);
    majPosition(&pos); 
    
    // On dessine le plateau
    afficherPosition(pos);

    // SAISIE DU FICHIER ET DE LA DESCRIPTION
    char nomFichier[MAX_CHEMIN];
    demanderFichier(nomFichier);

    char description[MAX_DESC] = ""; 
    demanderDescription(description);

    printf("Description : %s\n", description);
    printf("Enregistrement de %s\n", nomFichier);

    // CRÉATION DU FICHIER FINAL (On lui donne l'original intact !)
    sauverPositionDiag(nomFichier, numDiag, description, strFenrleOriginal, pos);

    return 0;
}