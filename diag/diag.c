#include <stdio.h>
#include <pontu.h>
#include <stdlib.h>
#include "diag.h"

void transmettre_JSON(const char* nom_fichier, DiagrammePontu d){
	int i;
	FILE *f = fopen(nom_fichier, "w");
	
	//Verification d'ouverture du fichier
	if(f==NULL){
		printf("Impossible d'ouvrir le fichier");
		return;
	}
	
	//Ecriture du fichier avec le bon format
	fprint(f, "traiterJson({\n");
	fprint(f, "\"trait\": %hhu", d.trait);
	fprint(f, "\"premierRoiBloque\": %hhu", d.premierRoiBloque);
	fprint(f, "\"j1\":{\"pions\":[%hhu,%hhu],\"roi\":%hhu},\n", d.j1.pions[0], d.j1.pions[1], d.j1.pions[2]);
	fprint(f, "\"j2\":{\"pions\":[%hhu,%hhu],\"roi\":%hhu},\n", d.j2.pions[0], d.j2.pions[1], d.j2.pions[2]);
	fprint(f, "\"ponts\":[\n");
	//Ecriture des ponts en colonne
	for(i=0; i<40, i++){
		//Ecriture du numéro
		fprint(f, "%hhu", d.bitmapPonts[i]);
		
		//Ecriture de la virgule (car le dernier n'en a pas)
		if(i<39){
			fprint(f, ",\n");
		}
		else{
			fprint(f, "\n");
		}
	}
	fprint(f, "]});");
	fclose(f);
	printf("Le fichier a été mis a jour avec succès\n");
}

int main(int argc, char ** argv){

	printf("A completer !\n"); 
}

/*Gestion des arguments (argc/argv) : Écrire la logique qui vérifie si le 
numéro de diagramme et la chaîne FENRLE sont présents au lancement.*/

//Il doit y avoir 3 arguments : Le nom du programme, numéro du diagramme et la position
if (argc != 3)
{
	return -1;
}

//transformer argv[1] en un entier
int num=atoi(const char *argc);

//Copie le pointeur argv[2] dans une variable
char* position = argv[2] 

printf("\nQuelle est le nom du fichier de sortie ?");
//faire un fgets sinon scanf s'arrete au premier espace
scanf("%s", fileName)
FILE* fileName.json
getPositionInitiale











/* Module de saisie interactive : Créer les fonctions demandant à 
l'utilisateur le nom du fichier et la description.*/

/*Logique des valeurs par défaut : Coder la condition qui remplace une 
saisie vide par le nom de fichier standard (ex: output.json).*/

/*Nettoyage des chaînes : S'assurer que les textes saisis ne contiennent pas de 
caractères interdits pour un nom de fichier.!/


