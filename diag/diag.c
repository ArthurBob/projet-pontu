#include <stdio.h>
#include <pontu.h>
#include <stdlib.h>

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


