#include <stdio.h>
#include <pontu.h>
#include "utils.h" // on importe ici les fonctions qui sont dans utils.c
#include <stdlib.h> // permet d'utiliser system("clear")

#define TAILLE_MAX_CHEMIN 256

int main(int argc, char** argv) {
    char nomFichier[TAILLE_MAX_CHEMIN];
    
    // Appel de la fonction qui determine le chemin de sauvegarde
    determinerCheminSauvegarde(argc, argv, nomFichier); 

    printf("Le jeu va sauvegarder dans : %s\n", nomFichier);
    
    // 3. Initialisation du plateau vide
    T_Position pos = getPositionInitiale();

    // 4. LA PHASE DE PLACEMENT (On appelle la fonction de ton binôme)
    // On met un & devant pos car la fonction a besoin d'un pointeur pour modifier le plateau
    phasePlacement(&pos, nomFichier);

    printf("\n--- DEBUG ---\n");
    printf("Trait au joueur : %d\n", pos.trait);
    printf("Partie finie ? %s\n", partieFinie(pos) ? "OUI" : "NON");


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


        // variable pour savoir si la saisie a bien fonctionné (Remplacé 'int' par 'octet')
        char ligneSaisie[100]; // Pour lire la ligne entière tapée par le joueur
        octet saisieCorrecte = 0;

        //Gestion de la saisie selon la situation du jeu

        //nbcPions renvoie le nombre de mouvements de pions possibles 
        if(coupsPossibles.nbcPions == 0) {  
            // Règle spéciale de Pontu : le joueur ne peut bouger aucun pion, 
            // il doit donc juste retirer un pont.
            printf("Vous etes bloque ! Entrez juste le numero du pont a retirer : ");

            // UNKNOWN est défini à 255 dans le fichier pontu.h
            coup_joue.origine = UNKNOWN;
            coup_joue.destination = UNKNOWN;

            // Saisie du pont (Utilisation de fgets pour éviter les bugs de boucle infinie)
            if (fgets(ligneSaisie, sizeof(ligneSaisie), stdin) != NULL) {
                // On vérifie qu'il a bien lu 1 nombre
                if (sscanf(ligneSaisie, "%hhu", &coup_joue.pont) == 1) {
                    saisieCorrecte = 1;
                }
            }
        }
        else {
            // Cas classique : le joueur se deplace et retire un pont 
            printf("Entrer origine destination pont (ex: 12 13 8) : ");
            
            if (fgets(ligneSaisie, sizeof(ligneSaisie), stdin) != NULL) {
                // On vérifie qu'il a bien lu les 3 nombres
                if (sscanf(ligneSaisie, "%hhu %hhu %hhu", &coup_joue.origine, &coup_joue.destination, &coup_joue.pont) == 3) {
                    saisieCorrecte = 1;
                }
            }
        }


        // On verifie si le coup est complet (saisieCorrecte) ET s'il est légal (estValide)
        if(saisieCorrecte == 1 && estValide(pos, coup_joue) == VRAI) {
            pos = jouerCoup(pos, coup_joue); // on met a jour le plateau
            majPosition(&pos); // Met à jour les variables internes (comme le trait)
            
            sauverPosition(pos, nomFichier);
        }
        else {
            // Ton message d'erreur personnalisé !
            printf("\nDeplacement pas possible, veuillez reessayer.\n");
            printf("Appuyez sur Entree pour recommencer le tour... ");
            
            // viderBuffer() agit ici comme une pause parfaite, attendant la touche Entrée
            viderBuffer(); 
        }

    }

    system("clear");
    printf("\n====================================\n");
    printf("      LA PARTIE EST TERMINEE !      \n");
    printf("====================================\n\n");
    
    afficherPosition(pos); 
    
    // Le score de chacun
    T_Score scoreFinal = calculerScore(pos); 
    afficherScore(scoreFinal);

    // Le vainqueur (Remplacé 'int' par 'octet')
    octet vainqueur = partieFinie(pos);
    
    if (vainqueur == 1) {
        printf("\nVICTOIRE ! Le Joueur 1 (Rouge) remporte la partie !\n\n");
    } else if (vainqueur == 2) {
        printf("\nVICTOIRE ! Le Joueur 2 (Bleu) remporte la partie !\n\n");
    } else {
        printf("\nMATCH NUL ! Egalite parfaite !\n\n");
    }

    return 0;
}