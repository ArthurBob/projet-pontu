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
octet num=atoi(argv[1]);

//Copie le pointeur argv[2] dans une variable
char* position = argv[2]; //pb

/* 2- Module de saisie interactive : Créer les fonctions demandant à 
l'utilisateur le nom du fichier et la description.*/

char fileName[100];
printf("\nQuelle est le nom du fichier de sortie ?");
fflush(stdout); 
scanf(" %99[^\n]", fileName); // Lit tout sauf le \n
getchar(); // Consomme le \n restant en fin de saisie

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

// void transmettre_JSON(fileName, description);

return 0;	
}

void transmettre_JSON(const char* nom_fichier, T_Position d){
    int i;
    FILE *f = fopen(nom_fichier, "w");
    
    if(f==NULL){
        printf("Impossible d'ouvrir le fichier\n");
        return;
    }
    
    fprintf(f, "traiterJson({\n");
    fprintf(f, "\"trait\": %hhu,\n", d.trait);
    fprintf(f, "\"premierRoiBloque\": %hhu,\n", d.premierRoiBloque);
    
    // Correction des accès : d.j1 est un tableau de T_Pion, on accède au champ .ile
    fprintf(f, "\"j1\":{\"pions\":[%hhu,%hhu],\"roi\":%hhu},\n", d.j1[0].ile, d.j1[1].ile, d.j1[2].ile);
    fprintf(f, "\"j2\":{\"pions\":[%hhu,%hhu],\"roi\":%hhu},\n", d.j2[0].ile, d.j2[1].ile, d.j2[2].ile);
    
    fprintf(f, "\"ponts\":[\n");
    for(i=0; i<40; i++){ // Correction ici : ";" au lieu de ","
        fprintf(f, "%hhu", d.bitmapPonts[i]);
        if(i<39){
            fprintf(f, ",\n");
        } else {
            fprintf(f, "\n");
        }
    }
    fprintf(f, "]});");
    fclose(f);
    printf("Le fichier %s a été mis a jour avec succès\n", nom_fichier);
}