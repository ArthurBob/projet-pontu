#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

void viderBuffer() {
    int c = 0;
    while ((c = getchar()) != '\n' && c != EOF);
}

void sauverPosition(T_Position p, char *nomFichier) {
	// Ouverture du fichier en mode ecriture, on ecrase donc aussi le precedent
	FILE *f = fopen(nomFichier, "w");
	
	
	// On verifie si l'ouverture a réussi
	if (f == NULL) {
		// on affiche l'erreur sur la sortie d'erreur standard (stderr)
		fprintf(stderr, "ERREUR : Impossible d'écrire dans %s\n", nomFichier); 
		// On quitte la fonction immediatement pour eviter le plantage du programme
		return;
	}
	
	// Le fichier doit commencer par cet appel de fonction pour etre lu par le web
	fprintf(f, "traiterJson({\n");
	
	// Utilisation des macros du fichier .h
	// Utilisation du format %hhu pour le type octet
	fprintf(f, "  %s: %hhu,\n", STR_TURN, p.trait);
	fprintf(f, "  %s: %hhu,\n", STR_FKB, p.premierRoiBloque);
	
	
	// JOUEUR 1 Rouge : Positions des pions et du roi 
	// Note : p.j1[2].ile est le Roi selon la structure T_Position 
	// p.j1[2] : C'est le "contenant" (le pion/roi lui-même).
	// p.j1[2].ile : C'est le "contenu" (le numéro de la case où il est posé).
	

	fprintf(f, "  %s:{\n", STR_J1);
	fprintf(f, "    %s:[%hhu,%hhu],\n", STR_PAWNS, p.j1[0].ile, p.j1[1].ile);
    fprintf(f, "    %s:%hhu\n", STR_KING, p.j1[2].ile);
    fprintf(f, "  },\n");
		
		
	// JOUEUR 2 Bleu : Identique pour le deuxième joueur
	fprintf(f, "  %s:{\n", STR_J2);
    fprintf(f, "    %s:[%hhu,%hhu],\n", STR_PAWNS, p.j2[0].ile, p.j2[1].ile);
    fprintf(f, "    %s:%hhu\n", STR_KING, p.j2[2].ile);
    fprintf(f, "  },\n");
            
    // Écriture du tableau des ponts, il y a 40 ponts
    fprintf(f, "  %s:[\n", STR_BRIDGES);
  
    // On parcourt les 40 ponts avec une boucle
    for (int i = 0; i < NBPONTS; i++) {
	  // On affiche l'état du pont (0 ou 1) avec %hhu
	  fprintf(f, "%hhu", p.bitmapPonts[i]);
	
		// On ajoute une virgule pour séparer les éléments, sauf pour le dernier
		// Condition pour ne pas mettre la virgule a la toute fin 
		if (i < NBPONTS - 1) {
            fprintf(f, ", ");
        }
       
    }
    
  //Fermeture des accolades et du fichier 
	fprintf(f, "]\n"); // Fin du tableau des ponts
	fprintf(f, "});\n"); // Fin de la fonction traiterJson
    fclose(f); //on ferme le fichier pour enregistrer les modifications.
	


}




/**
 * Vérifie si une île est déjà occupée par un pion (J1 ou J2).
 * Renvoie 1 (Vrai) si occupée, 0 (Faux) si l'île est libre.
 */
int est_occupee(T_Position p, octet ile_test) {
    // On vérifie les 3 pions (2 normaux + 1 roi) du Joueur 1 (Rouge)
    for (int i = 0; i < 3; i++) {
        if (p.j1[i].ile == ile_test) {
            return 1; // On a trouvé un pion J1 sur cette case !
        }
    }
    
    // On vérifie les 3 pions du Joueur 2 (Bleu)
    for (int i = 0; i < 3; i++) {
        if (p.j2[i].ile == ile_test) {
            return 1; // On a trouvé un pion J2 sur cette case !
        }
    }
    
    // Si on a parcouru tous les pions sans rien trouver, c'est libre.
    return 0; 
}

