#include <stdio.h>
#include <pontu.h>
#include <stdlib.h>
#include <string.h>
#include "diag.h"

int main(int argc, char ** argv){

    // 1- Gestion des arguments
    if (argc != 3)
    {
        printf("Usage : %s <num_diag> <FENRLE>\n", argv[0]);
        return -1;
    }

    int i;
    octet num = (octet)atoi(argv[1]); // Numéro du diagramme
    char* position = argv[2];         // Chaîne FENRLE (ex: "6ppr7PPR6 p40 r")

    // 2- Transformation du FENRLE en structure T_Position
    T_Position maPosition = decoder_FENRLE(position);

    // 3- Module de saisie interactive
    char fileName[100];
    printf("\nQuelle est le nom du fichier de sortie ? ");
    fflush(stdout); 
    
    // Nettoyage buffer et lecture sécurisée
    scanf(" %99[^\n]", fileName); 
    while (getchar() != '\n'); 

    if (strlen(fileName) == 0) strcpy(fileName, "diagramme");

    char fullPath[150];
    sprintf(fullPath, "%s.json", fileName);

    char description[300];
    printf("Quelle est la description du fichier ? ");
    fflush(stdout);
    
    if (fgets(description, sizeof(description), stdin)) {
        description[strcspn(description, "\n")] = 0;
    }

    if (strlen(description) == 0) strcpy(description, "Pas de description");

    // 4- Appel de la fonction de transmission
    transmettre_JSON(fullPath, maPosition);

    return 0;   
}

// --- FONCTION DE DECODAGE FENRLE ---
T_Position decoder_FENRLE(char* fen) {
    T_Position pos = {0}; 
    int i = 0, ile_actuelle = 0;
    int index_j1 = 0, index_j2 = 0;

    // Tous les ponts sont présents par défaut
    for(int b=0; b<40; b++) pos.bitmapPonts[b] = 1;

    while (fen[i] != ' ' && fen[i] != '\0') {
        if (fen[i] >= '0' && fen[i] <= '9') {
            int nb_vides = 0;
            while(fen[i] >= '0' && fen[i] <= '9') {
                nb_vides = nb_vides * 10 + (fen[i] - '0'); //
                i++;
            }
            ile_actuelle += nb_vides;
        } 
        else {
            if (fen[i] == 'p' || fen[i] == 'r') { // Joueur 2 (Bleu/Minuscules)
                pos.j2[index_j2].ile = (octet)ile_actuelle;
                index_j2++;
            } 
            else if (fen[i] == 'P' || fen[i] == 'R') { // Joueur 1 (Rouge/Majuscules)
                pos.j1[index_j1].ile = (octet)ile_actuelle;
                index_j1++;
            }
            ile_actuelle++;
            i++;
        }
    }

    // Détermination du trait (r ou b à la fin)
    if (fen[strlen(fen)-1] == 'r') pos.trait = ROU;
    else if (fen[strlen(fen)-1] == 'b') pos.trait = BLE;

    return pos;
}

// --- FONCTION DE GENERATION JSON ---
void transmettre_JSON(const char* nom_fichier, T_Position d){
    int i;
    FILE *f = fopen(nom_fichier, "w");
    
    if(f==NULL){
        printf("Erreur : Impossible de créer le fichier %s\n", nom_fichier);
        return;
    }
    
    fprintf(f, "traiterJson({\n");
    fprintf(f, "  \"trait\": %hhu,\n", d.trait);
    fprintf(f, "  \"premierRoiBloque\": %hhu,\n", d.premierRoiBloque);
    
    fprintf(f, "  \"j1\":{\"pions\":[%hhu,%hhu],\"roi\":%hhu},\n", d.j1[0].ile, d.j1[1].ile, d.j1[2].ile);
    fprintf(f, "  \"j2\":{\"pions\":[%hhu,%hhu],\"roi\":%hhu},\n", d.j2[0].ile, d.j2[1].ile, d.j2[2].ile);
    
    fprintf(f, "  \"ponts\":[\n");
    for(i=0; i<40; i++){ 
        fprintf(f, "    %hhu", d.bitmapPonts[i]);
        if(i<39) fprintf(f, ",\n");
        else fprintf(f, "\n");
    }
    fprintf(f, "  ]\n});");
    fclose(f);
    printf("\nSuccès : Le fichier %s a été généré.\n", nom_fichier);
}