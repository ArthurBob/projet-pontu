#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "diag_utils.h"
#include "../standalone/utils.h"

// ==========================================
// MICRO-FONCTIONS 
// ==========================================

void decoderIles(char* blocIles, T_Position* pos) {
    int ile_actuelle = 0; 
    
    int pions_rouges_places = 0;
    int rois_rouges_places = 0;
    int pions_bleus_places = 0;
    int rois_bleus_places = 0;
    
    // Le drapeau pour ne pas bégayer l'erreur des îles !
    int avertissement_iles = 0; 

    for (int i = 0; blocIles[i] != '\0'; i++) {
        char c = blocIles[i];

        if (c >= '0' && c <= '9') {
            int nb_vides = 0;
            while (blocIles[i] >= '0' && blocIles[i] <= '9') {
                nb_vides = nb_vides * 10 + (blocIles[i] - '0');
                i++;
            }
            i--; 
            
            ile_actuelle += nb_vides;
            
            // Sécurité avec le drapeau du prof
            if (ile_actuelle > 25 && avertissement_iles == 0) { 
                fprintf(stderr, "Attention: FEN: trop grand nombre d'îles\n");
                avertissement_iles = 1; // On lève le drapeau !
            }
        } 
        else if (c == 'p') {
            if (pions_rouges_places < 2) {
                pos->j1[pions_rouges_places].ile = ile_actuelle;
                pions_rouges_places++;
                ile_actuelle++;
            } else {
                fprintf(stderr, "Attention: FEN: tous les pions rouges ont déjà été placés\n");
                // On ne fait plus ile_actuelle++ (Correction du curseur fantôme)
            }
        } 
        else if (c == 'r') {
            if (rois_rouges_places < 1) {
                pos->j1[2].ile = ile_actuelle; 
                rois_rouges_places++;
                ile_actuelle++;
            } else {
                fprintf(stderr, "Attention: FEN: roi rouge déjà placé\n");
            }
        } 
        else if (c == 'P') {
            if (pions_bleus_places < 2) {
                pos->j2[pions_bleus_places].ile = ile_actuelle;
                pions_bleus_places++;
                ile_actuelle++;
            } else {
                fprintf(stderr, "Attention: FEN: tous les pions bleus ont déjà été placés\n");
            }
        } 
        else if (c == 'R') {
            if (rois_bleus_places < 1) {
                pos->j2[2].ile = ile_actuelle; 
                rois_bleus_places++;
                ile_actuelle++;
            } else {
                fprintf(stderr, "Attention: FEN: roi bleu déjà placé\n");
            }
        } 
        else {
            fprintf(stderr, "Attention: FEN: caractere '%c' non reconnu\n", c);
        }
    }

    if (pions_rouges_places < 2 || rois_rouges_places < 1 || 
        pions_bleus_places < 2 || rois_bleus_places < 1) {
        fprintf(stderr, "Attention: FEN: Il manque des pions\n");
    }
}





void decoderPonts(char* blocPonts, T_Position* pos) {
    // 1. SÉCURITÉ : La chaîne doit toujours commencer par 'p' (présent) ou 'a' (absent)
    if (blocPonts[0] != 'p' && blocPonts[0] != 'a') {
        fprintf(stderr, "Attention: RLE: doit commencer par 'p' ou 'a'\n");
        return;
    }

    char etatActuel = blocPonts[0]; // On mémorise l'état de départ
    int nbPontsPlaces = 0;          // Compteur de sécurité
    int i = 1;                      // On commence à lire après la 1ère lettre

    // On parcourt tout le bloc RLE
    while (blocPonts[i] != '\0') {
        
        // CAS 1 : C'est un chiffre (ex: "40" ou "5")
        if (blocPonts[i] >= '0' && blocPonts[i] <= '9') {
            int quantite = 0;
            
            // On extrait le nombre complet (notre fameuse astuce mathématique)
            while (blocPonts[i] >= '0' && blocPonts[i] <= '9') {
                quantite = quantite * 10 + (blocPonts[i] - '0');
                i++;
            }

            // On place les ponts un par un
            for (int j = 0; j < quantite; j++) {
                // SÉCURITÉ ANTI-PLANTAGE : On n'écrit que si on est dans les limites du tableau !
                if (nbPontsPlaces < NBPONTS) { 
                    pos->bitmapPonts[nbPontsPlaces] = (etatActuel == 'p') ? 1 : 0;
                }
                nbPontsPlaces++; // On compte toujours pour détecter les dépassements
            }
        } 
        
        // CAS 2 : C'est un deux-points ':', on inverse l'état
        else if (blocPonts[i] == ':') {
            etatActuel = (etatActuel == 'p') ? 'a' : 'p';
            i++;
        } 
        
        // CAS 3 : Le prof a tapé n'importe quoi (ex: "p40X")
        else {
            fprintf(stderr, "Attention: RLE: caractere '%c' non reconnu\n", blocPonts[i]);
            i++;
        }
    }

    // --- VÉRIFICATIONS FINALES ---
    
    // Si le prof a mis trop de ponts (ex: "p50")
    if (nbPontsPlaces > NBPONTS) {
        fprintf(stderr, "Attention : RLE: trop grand nombre de ponts\n");
    } 
    // Si le prof n'a pas mis assez de ponts (ex: "p20")
    else if (nbPontsPlaces < NBPONTS) {
        fprintf(stderr, "Attention: RLE: trop petit nombre de ponts\n");
        
        // Astuce : Le prof complète les trous manquants avec le dernier état connu
        while (nbPontsPlaces < NBPONTS) {
            pos->bitmapPonts[nbPontsPlaces] = (etatActuel == 'p') ? 1 : 0;
            nbPontsPlaces++;
        }
    }
}

void decoderTrait(char* blocTrait, T_Position* pos) {
    if (blocTrait[0] == 'r') {
        pos->trait = ROU;
    } else if (blocTrait[0] == 'b') {
        pos->trait = BLE;
    } else {
        fprintf(stderr, "Attention : TRAIT: caractere '%c' non reconnu\n", blocTrait[0]);
    }

    // Gestion du premier roi bloqué
    if (strlen(blocTrait) > 1) {
        if (blocTrait[1] == 'R') pos->premierRoiBloque = ROU;
        else if (blocTrait[1] == 'B') pos->premierRoiBloque = BLE;
        else fprintf(stderr, "Attention : FKB: caractere '%c' non reconnu\n", blocTrait[1]);
    }
}

// ==========================================
// FONCTION PRINCIPALE APPELÉE PAR LE MAIN
// ==========================================

void decoderFENRLE(char* fenrle, T_Position* pos) {
    // Découpage de la chaîne
    char* blocIles = strtok(fenrle, " ");
    char* blocPonts = strtok(NULL, " ");
    char* blocTrait = strtok(NULL, " ");

    // Sécurité
    if (blocIles == NULL || blocPonts == NULL || blocTrait == NULL) {
        fprintf(stderr, "Erreur : La chaine FENRLE est incomplete !\n");
        return; 
    }

#ifdef __DEBUG__
    printf("\n[DEBUG] --- DÉCOUPAGE FENRLE ---\n");
    printf("[DEBUG] Iles  : %s\n", blocIles);
    printf("[DEBUG] Ponts : %s\n", blocPonts);
    printf("[DEBUG] Trait : %s\n", blocTrait);
#endif

    // Appel des micro-fonctions
    decoderIles(blocIles, pos);
    decoderPonts(blocPonts, pos);
    decoderTrait(blocTrait, pos);
}

void demanderFichier(char* nomFichier) {
    printf("Fichier ? [diag.js] ");
    
    // On lit la saisie
    if (fgets(nomFichier, MAX_CHEMIN, stdin) != NULL) {
        // strcspn permet de trouver le '\n' (la touche Entrée) et de le remplacer par \0 pour couper la chaîne
        nomFichier[strcspn(nomFichier, "\n")] = '\0';
    }

    // Si le joueur a juste tapé Entrée (la chaîne est vide), on met la valeur par défaut
    if (strlen(nomFichier) == 0) {
        strcpy(nomFichier, "diag.js");
    }
}


void demanderDescription(char* description) {
    printf("Description (vous pouvez saisir du HTML, Ctrl+D pour terminer) ? []\n");
    
    char ligne[1000];
    description[0] = '\0'; // On s'assure que la description de base est vide

    // fgets renvoie NULL quand le joueur fait Ctrl+D 
    while (fgets(ligne, sizeof(ligne), stdin) != NULL) {
        
        // On cherche si la ligne contient un saut de ligne '\n'
        char* sautDeLigne = strchr(ligne, '\n');
        if (sautDeLigne != NULL) {
            *sautDeLigne = '\0'; // On efface le \n
            
            
            if (strlen(description) + strlen(ligne) + 7 < MAX_DESC) {
                strcat(description, ligne);
                strcat(description, "<br />"); // On remplace l'Entrée par un saut de ligne HTML
            } else {
                fprintf(stderr, "Attention: Description trop longue, tronquee.\n");
                break; // On arrête tout si ça déborde
            }
        } else {
            // S'il n'y a pas de saut de ligne (la toute dernière ligne avant le Ctrl+D par exemple)
            if (strlen(description) + strlen(ligne) < MAX_DESC) {
                strcat(description, ligne);
            }
        }
    }
    printf("\n"); // Juste pour faire un affichage propre dans le terminal après le Ctrl+D
}

// ==========================================
// DEFI 3 : SAUVEGARDE DU DIAGRAMME (.js)
// ==========================================

void sauverPositionDiag(char* nomFichier, int numDiag, char* description, char* fenrle, T_Position p) {
    FILE *f = fopen(nomFichier, "w");
    
    // On vérifie si l'ouverture a réussi
    if (f == NULL) {
        fprintf(stderr, "ERREUR : Impossible d'écrire dans %s\n", nomFichier); 
        return; // On quitte pour éviter le plantage
    }
    
    // Le format EXACT généré par le binaire du prof (sans espaces après les ':')
    // Utilisation des macros définies dans pontu.h
    fprintf(f, "traiterJson({\n");
    fprintf(f, "%s:%hhu,\n", STR_TURN, p.trait);
    fprintf(f, "%s:%d,\n", STR_NUMDIAG, numDiag);
    fprintf(f, "%s:\"%s\",\n", STR_NOTES, description);
    fprintf(f, "%s:\"%s\",\n", STR_FEN, fenrle);
    fprintf(f, "%s:%hhu,\n", STR_FKB, p.premierRoiBloque);
    
    // JOUEUR 1
    fprintf(f, "%s:{%s:[%hhu,%hhu],%s:%hhu},\n", 
            STR_J1, STR_PAWNS, p.j1[0].ile, p.j1[1].ile, STR_KING, p.j1[2].ile);
        
    // JOUEUR 2
    fprintf(f, "%s:{%s:[%hhu,%hhu],%s:%hhu},\n", 
            STR_J2, STR_PAWNS, p.j2[0].ile, p.j2[1].ile, STR_KING, p.j2[2].ile);
            
    // PONTS (Avec un saut de ligne pour chaque pont comme la version du prof)
    fprintf(f, "%s:[\n", STR_BRIDGES);
    for (int i = 0; i < NBPONTS; i++) {
        fprintf(f, "%hhu", p.bitmapPonts[i]);
        
        // Condition pour mettre une virgule partout sauf à la toute fin
        if (i < NBPONTS - 1) {
            fprintf(f, ",\n"); 
        } else {
            fprintf(f, "\n");   
        }
    }
    
    // Fermeture des accolades et du fichier 
    fprintf(f, "]\n"); 
    fprintf(f, "});\n"); 
    
    fclose(f); 
}