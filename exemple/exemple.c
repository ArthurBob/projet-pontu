#include <stdio.h>
#include <stdlib.h>
#include <pontu.h>

int main(void) {
	T_Position p; 
	T_ListesCoups l; 

	printf0("Création de la position initiale ...\n"); 
	p = getPositionInitialeStandard();
	
	// NB: si on choisissait la pos initiale sans pièces, il faudrait encore spécifier les positions des pions 
	// ET mettre à jour leurs nbVoisins comme ceci : 
	// p = getPositionInitiale();
	// choisir pions...
	// majPosition(&p); 

	printf1("Numéro du coup actuel : %d\n", p.numCoup); 
	
	printf0("Récupération des coups légaux de la position initiale ...\n"); 
	l = getCoupsLegaux(p); 
	// afficherListesCoups(l);
	
	printf("Ceci est un programme d'exemple pour le livrable 1\n");
	printf("Depuis la position initiale standard du jeu, il y a %hhu déplacements possibles et %hhu ponts à enlever\n", l.nbcPions, l.nbcPonts);

	printf("Depuis la position initiale du jeu, le trait est aux %s\n", COLNAME(p.trait));
	
	return 0;
}
