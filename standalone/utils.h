#ifndef UTILS_H
#define UTILS_H
#define TAILLE_MAX_CHEMIN 256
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


int est_occupee(T_Position p, octet ile_test);


void phasePlacement(T_Position *p, char *nomFichier);



/**
 * @brief Détermine le chemin absolu du fichier de sauvegarde.
 * * Si un argument est fourni, il est utilisé (avec ajout automatique de web/data/ 
 * si ce n'est pas un chemin absolu). Sinon, utilise un chemin par défaut.
 * * @param argc Nombre d'arguments du programme.
 * @param argv Tableau des arguments.
 * @param cheminFinal Buffer (tableau) où sera stocké le chemin construit.
 */
void determinerCheminSauvegarde(int argc, char** argv, char* cheminFinal);


#endif