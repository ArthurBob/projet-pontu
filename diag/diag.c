#include <stdio.h>
#include <pontu.h>
#include <stdlib.h>
#include <string.h>
#include "diag.h"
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


