#include <stdio.h>
#include <pontu.h>
#include <stdlib.h>
<<<<<<< HEAD
#include <string.h>
#include "diag.h"
=======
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

>>>>>>> 13c64058e3211ed98f4f2cef73100b65d07d95dc
int main(int argc, char ** argv){

/* 1- Gestion des arguments (argc/argv) : Écrire la logique qui vérifie si le 
numéro de diagramme et la chaîne FENRLE sont présents au lancement.*/

int i;
//Il doit y avoir 3 arguments : Le nom du programme, numéro du diagramme et la position
if (argc != 3)
{
	return -1;
}

//transformer argv[1] en un entier
int num=atoi(argv[1]);

//Copie le pointeur argv[2] dans une variable
char* position = argv[2];

/* 2- Module de saisie interactive : Créer les fonctions demandant à 
l'utilisateur le nom du fichier et la description.*/

char fileName[100];
printf("\nQuelle est le nom du fichier de sortie ?");
while (getchar() != '\n'); // Vide le buffer
fgets(fileName, sizeof(fileName), stdin);

//Enlever le \n en trop à la fin de la chaîne
for (i=0; i<strlen(fileName); i++)
{
	if (fileName[i] == '\n')
	{
		fileName[i] = '\0';
	}
}
//Test si nom de fichier vide pour éviter d'avoir un .json simple
if (strlen(fileName) == 0)
{
	strcpy(fileName, "diagramme");
}

//Fusionne le nom du fichier et l'extension .json
char fullPath[150];
sprintf(fullPath, "%s.json", fileName);

char description[300];
printf("\nQuelle est la description du fichier");
fgets(description, sizeof(description), stdin);

//Enlever le \n en trop à la fin de la chaîne
for (i=0; i<strlen(description); i++)
{
	if (description[i] == '\n')
	{
		description[i] = '\0';
	}
}

/*Logique des valeurs par défaut : Coder la condition qui remplace une 
saisie vide par le nom de fichier standard*/

//Test si nom de fichier vide pour éviter d'avoir un .json simple
if (strlen(description) == 0)
{
	strcpy(description, "Pas de description");
}

//ouvrir le fichier
FILE* monFichier = fopen(fullPath, "w");
if (monFichier == NULL)
{
	printf("\nImpossible d'ouvrir le fichier");
	return 1;
}

return 0;	
}


