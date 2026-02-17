#ifndef DIAG_UTILS_H
#define DIAG_UTILS_H

#include <pontu.h>

#define MAX_DESC 10000 
#define MAX_CHEMIN 256

// Décoder la chaîne secrète
void decoderFENRLE(char* fenrle, T_Position* pos);

// Gérer la saisie 
void demanderFichier(char* nomFichier);
void demanderDescription(char* description);

void sauverPositionDiag(char* nomFichier, int numDiag, char* description, char* fenrle, T_Position p);

#endif