#ifndef UTILS_H
#define UTILS_H

#include "pontu.h"

// Déclarations des fonctions

/**
 * @brief Vide le flux d'entrée standard (stdin).
 * * Utile après un scanf pour éviter que les caractères restants 
 * (comme le '\n' ou des lettres) ne fassent planter les saisies suivantes.
 */
void viderBuffer();

/**
 * @brief Sauvegarde l'état actuel du plateau dans un fichier au format JSON/JS.
 * * Cette fonction parcourt la structure T_Position et écrit les données
 * formatées pour être lues par l'interface web (pontu-refresh.html).
 * * @param pos La structure contenant l'état complet du jeu.
 * @param nomFichier Le chemin vers le fichier de destination (ex: "web/data/refresh-data.js").
 * * @return void
 */
void sauverPosition(T_Position pos, char* nomFichier);





void viderBuffer();
void sauverPosition(T_Position p, char *nomFichier);
int est_occupee(T_Position p, octet ile_test);


#endif