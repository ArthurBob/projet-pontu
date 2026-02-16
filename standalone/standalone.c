#include <stdio.h>
#include <pontu.h>
#include "utils.h" // on importe ici les fonctions qui sont dans utils.c
#include <stdlib.h> // permet d'utiliser system("clear")



int main(int argc, char** argv) {


    // 1. Définir un nom de fichier par défaut
    char* nomFichier = "web/data/refresh-data.js";

    // 2. Si l'utilisateur a donné un argument, on l'utilise
    if (argc > 1) {
        nomFichier = argv[1];
    }

    printf("Le jeu va sauvegarder dans : %s\n", nomFichier);
    
    // 3. Initialisation du plateau vide
    T_Position pos = getPositionInitialeStandard();
    sauverPosition(pos, nomFichier);

    // 4. LA PHASE DE PLACEMENT (On appelle la fonction de ton binôme)
    // On met un & devant pos car la fonction a besoin d'un pointeur pour modifier le plateau
    phasePlacement(&pos, nomFichier);



    while(!partieFinie(pos)) { // La fonction partieFinie retourne un booleen 
        // Comme si on faisait un clear dans le terminal, ca permet d'avoir un affichage plus propre
        system("clear"); 
        puts("Positions actuelle : "); // Puts ajoute automatiquement un '/n' a la fni 
        afficherPosition(pos);
        T_Score score = calculerScore(pos); 
        afficherScore(score);

        // On récupère les coups possibles pour analyser la situation
        T_ListesCoups coupsPossibles = getCoupsLegaux(pos);
        T_Coup coup_joue; // La variable qui va stocker le choix du joueur

        //Gestion de la saisie selon la situation du jeu

        //nbcPions renvoie le nombre de mouvements de pions possibles 
        if(coupsPossibles.nbcPions == 0) {  
            // Règle spéciale de Pontu : le joueur ne peut bouger aucun pion, 
            // il doit donc juste retirer un pont.
            printf("Vous etes bloque ! Entrez juste le numero du pont a retirer : ");

            // UNKNOWN est défini à 255 dans le fichier pontu.h
            coup_joue.origine = UNKNOWN;
            coup_joue.destination = UNKNOWN;

            // Saisie du pont (Ici on utilise un scanf classique pour l'instant)
            scanf("%hhu", &coup_joue.pont);
        }
        else {
            // Cas classique : le joueur se deplace et retire un pont 
            printf("Entrer origine destination pont (ex: 12 13 8) : ");
            scanf("%hhu %hhu %hhu", &coup_joue.origine, &coup_joue.destination, &coup_joue.pont);
        }


        // Verifie si le coup tape par l joueur est autorisé
        if(estValide(pos, coup_joue) == VRAI) {
            pos = jouerCoup(pos, coup_joue); // on met a jour le plateau
            majPosition(&pos); // Met à jour les variables internes (comme le trait)
            
            sauverPosition(pos, nomFichier);

        }
        else {
            // Si le coup est invalide on affiche une erreur 
            fprintf(stderr, "Erreur : Coup invalide !\n");

            printf("Appuyez sur Entree pour recommencer le tour... \n");
            viderBuffer(); // <-- TA FONCTION FAIT LE TRAVAIL ICI

        }


    }





    return 0;
}




