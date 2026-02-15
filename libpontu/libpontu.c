#include <stdio.h>
#include <pontu.h>
#include <topologie.h>

octet nbVoisins(T_Position pos, octet numIle) {
	// renvoie le nombre d'îles accessibles depuis une île
	// NB : numIle commence à 0
	T_Voisins v = getVoisins(pos, numIle); 
	return v.nb; 
}

T_Voisins getVoisins(T_Position p, octet numIle) {
	// renvoie la liste des îles accessibles depuis une île
	// NB : numIle commence à 0
	octet i; 
	octet i1, i2; 
	T_Voisins v = {0}; 
	for(i=0;i<NBPONTS;i++) {
		i1 = topologie[i].ile1; 
		i2 = topologie[i].ile2; 
		if ( (p.bitmapPonts[i]) && ( (i1==numIle) || (i2==numIle) )) {
			v.iles[v.nb++] = (i1==numIle) ? i2 : i1; 
		}
	}
	return v;
}

void afficherVoisins(T_Voisins v) {
	octet i; 
	for(i=0;i<v.nb;i++) {
		printf("%d ",v.iles[i]);
	}
	printf("\n");
}

T_Position getPositionInitiale() {
	return positionInitiale ;
}

T_Position getPositionInitialeStandard() {
	return positionInitialeStandard ;
}


void afficherPosition(T_Position p) {
	octet i, first=1, nbPonts=0;  
	printf("numCoup : %hhu\n",p.numCoup);
	printf("trait : %s\n",COLNAME(p.trait));
	if (p.premierRoiBloque) 
		printf("premier roi bloqué : %s\n",COLNAME(p.premierRoiBloque));
	
	printf("ponts : ");
	for(i=0;i<NBPONTS;i++) { 
		if (p.bitmapPonts[i]) {
			if (! first) printf(", "); else first=0;
			printf("%hhu", i); nbPonts++; 
		} 
	}
	printf(" (%hhu ponts)\n", nbPonts);
	
	printf("rouges : "); 
	if (p.j1[0].ile == UNKNOWN) printf("? "); 
	else printf("%hhu ", p.j1[0].ile);
	
	if (p.j1[0].isole == VRAI) printf("!"); 
	else if (p.j1[0].isole != UNKNOWN) printf("(%hhu v.)", p.j1[0].nbVoisins); 
	
	if (p.j1[1].ile == UNKNOWN) printf(", ? "); 
	else printf(", %hhu ", p.j1[1].ile); 
	
	if (p.j1[1].isole == VRAI) printf("!"); 
	else if (p.j1[1].isole != UNKNOWN) printf("(%hhu v.)", p.j1[1].nbVoisins);
	
	if (p.j1[2].ile == UNKNOWN) printf(", Roi : ? "); 
	else printf(", Roi: %hhu ", p.j1[2].ile);
	
	if (p.j1[2].isole == VRAI) printf("!"); 
	else if (p.j1[2].isole != UNKNOWN) printf("(%hhu v.)", p.j1[2].nbVoisins);
	
	printf("\n");
	
	printf("bleus : "); 
	if (p.j2[0].ile == UNKNOWN) printf("? "); 
	else printf("%hhu ", p.j2[0].ile); 
	
	if (p.j2[0].isole == VRAI) printf("!"); 
	else if (p.j2[0].isole != UNKNOWN) printf("(%hhu v.)", p.j2[0].nbVoisins);
	
	if (p.j2[1].ile == UNKNOWN) printf(", ? "); 
	else printf(", %hhu ", p.j2[1].ile);
	
	if (p.j2[1].isole == VRAI) printf("!"); 
	else if (p.j2[1].isole != UNKNOWN) printf("(%hhu v.)", p.j2[1].nbVoisins);
	
	if (p.j2[2].ile == UNKNOWN) printf(", Roi : ? ");
	else printf(", Roi: %hhu ", p.j2[2].ile);
	
	if (p.j2[2].isole == VRAI) printf("!"); 
	else if (p.j2[2].isole != UNKNOWN) printf("(%hhu v.)", p.j2[2].nbVoisins);

	printf("\n");
}

octet estValide(T_Position p, T_Coup c) {
	octet i; 
	octet origine=c.origine; 
 	octet destination = c.destination; 
 	octet pont =c.pont; 
	octet occupees[NBILES] = {0};
	T_ListesCoups  lc; 
	
	// il faut que ce pont existe toujours 
	if (! p.bitmapPonts[pont]) return FAUX;
	
	// TODO : si pas de mouvement possible, on doit saisir origine, destination à UNKNOWN
	// Il faut vérifier dans ce cas qu'il n'y a pas d'autre mouvement possible 
	// sans doute pas optimal : on utilise getCoupsLegaux
	if ((origine == UNKNOWN) || (destination == UNKNOWN)) {
		lc = getCoupsLegaux(p); 
		if (lc.nbcPions==0) return VRAI; 
		else return FAUX;
	}
	
	// il faut que destination soit vide
	occupees[p.j1[0].ile] = ROU;
	occupees[p.j1[1].ile] = ROU;
	occupees[p.j1[2].ile] = ROU;
	occupees[p.j2[0].ile] = BLE;
	occupees[p.j2[1].ile] = BLE;
	occupees[p.j2[2].ile] = BLE;
	
	if (occupees[destination]) return FAUX; 
	
	// il faut que origine soit non vide (et au trait)
	if (p.trait == ROU) {
		if ( (origine != p.j1[0].ile) && (origine != p.j1[1].ile) && (origine != p.j1[2].ile) )
		return FAUX; 
	} else {
			if ( (origine != p.j2[0].ile) && (origine != p.j2[1].ile) && (origine != p.j2[2].ile) )
		return FAUX; 
	}
	
	// il faut qu'un pont existe (encore) entre les deux 
	for(i=0;i<NBPONTS;i++) {
		if (p.bitmapPonts[i] && (topologie[i].ile1==origine) && (topologie[i].ile2==destination)) 
			return VRAI; 
		if (p.bitmapPonts[i] && (topologie[i].ile1==destination) && (topologie[i].ile2==origine)) 
			return VRAI; 
	}
	
	return FAUX;
}

T_ListesCoups getCoupsLegaux(T_Position p) {

	T_ListesCoups l ={0};
	octet occupees[NBILES] = {0};
	octet ile1, ile2; 
	octet i; 
	octet p1, p2, p3; 
	
	occupees[p.j1[0].ile] = ROU;
	occupees[p.j1[1].ile] = ROU;
	occupees[p.j1[2].ile] = ROU;
	occupees[p.j2[0].ile] = BLE;
	occupees[p.j2[1].ile] = BLE;
	occupees[p.j2[2].ile] = BLE;
	
	if (p.trait == ROU) {
		p1 = p.j1[0].ile;
		p2 = p.j1[1].ile;
		p3 = p.j1[2].ile;
	} else {
		p1 = p.j2[0].ile;
		p2 = p.j2[1].ile;
		p3 = p.j2[2].ile;
	}
	
	for(i=0;i<NBPONTS;i++) {
	
		if (p.bitmapPonts[i]) {
			l.cPonts[l.nbcPonts++] = i; //ponts
			
			// pions 
			// pour chaque pont, on regarde si l'une des deux iles reliées héberge un des 3 pions
			ile1 = topologie[i].ile1; 
			ile2 = topologie[i].ile2;
			
			// penser à interdire les déplacements sur des iles occupées ! 
			
			if ((ile1==p1) && (!occupees[ile2])) { l.cPions[l.nbcPions].origine=ile1; l.cPions[l.nbcPions].destination=ile2; l.cPions[l.nbcPions++].pont = i; }
			if ((ile1==p2) && (!occupees[ile2])) { l.cPions[l.nbcPions].origine=ile1; l.cPions[l.nbcPions].destination=ile2; l.cPions[l.nbcPions++].pont = i; }
			if ((ile1==p3) && (!occupees[ile2])) { l.cPions[l.nbcPions].origine=ile1; l.cPions[l.nbcPions].destination=ile2; l.cPions[l.nbcPions++].pont = i; }
			
			if ((ile2==p1) && (!occupees[ile1])) { l.cPions[l.nbcPions].origine=ile2; l.cPions[l.nbcPions].destination=ile1; l.cPions[l.nbcPions++].pont = i; }
			if ((ile2==p2) && (!occupees[ile1])) { l.cPions[l.nbcPions].origine=ile2; l.cPions[l.nbcPions].destination=ile1; l.cPions[l.nbcPions++].pont = i; }
			if ((ile2==p3) && (!occupees[ile1])) { l.cPions[l.nbcPions].origine=ile2; l.cPions[l.nbcPions].destination=ile1; l.cPions[l.nbcPions++].pont = i; }
		}
	}
	 
	return l; 
}


void afficherListesCoups(T_ListesCoups l) {
	int i; int first=1; 
	printf("%hhu deplacements : ", l.nbcPions);
	for(i=0;i<l.nbcPions;i++) {
		if (! first) printf(", "); else first=0;
		printf("%hhu->%hhu(p%hhu)", l.cPions[i].origine, l.cPions[i].destination, l.cPions[i].pont);
	}
	
	first=1; 
	printf("\n%hhu ponts : ", l.nbcPonts);
	for(i=0;i<l.nbcPonts;i++) { 
		if (! first) printf(", "); else first=0;
		printf("%hhu",l.cPonts[i]); 
	}
	printf("\n");
}

T_Position jouerCoup(T_Position p, T_Coup c) {
	// NB: pas la peine du dupliquer p pour le modifier : c'est déjà une copie locale 
	
	if (!estValide(p,c)) {
		fprintf(stderr, "coup invalide !\n");
		return p;
	}
	
	// On déplace le (bon) pion 
	if (p.trait == ROU) {
		if (p.j1[0].ile == c.origine) p.j1[0].ile = c.destination; 
		if (p.j1[1].ile == c.origine) p.j1[1].ile = c.destination; 
		if (p.j1[2].ile == c.origine) p.j1[2].ile = c.destination; 
		
	} else {
			if (p.j2[0].ile == c.origine) p.j2[0].ile = c.destination; 
			if (p.j2[1].ile == c.origine) p.j2[1].ile = c.destination; 
			if (p.j2[2].ile == c.origine) p.j2[2].ile = c.destination; 
	}
	
	// On supprime le pont
	p.bitmapPonts[c.pont] = ABSENT; 
	
	// mettre à jour les libertés (effectives) des pions suite à cette suppression
	// mettre à jour le premier roi bloqué 
	// la suppression du pont fait évoluer les voisins
	// TODO : on doit pouvoir être plus efficace sans tout recompter à chaque fois... 
	
	majPosition(&p); 
	
	// On change le trait 
	p.trait = (p.trait==ROU) ? BLE : ROU; 
	
	// On incrément le numéro du coup 
	p.numCoup++; 
	
	
	return p; 
}

void majPosition(T_Position *p) {
	// utile au début juste après le choix des positions des pions
	// NB : on passe un pointeur... délicat en LE1
	 
	octet i,ile1, ile2; 
	
	p->j1[0].nbVoisins = 0; 
	p->j1[1].nbVoisins = 0; 
	p->j1[2].nbVoisins = 0; 
	p->j2[0].nbVoisins = 0; 
	p->j2[1].nbVoisins = 0; 
	p->j2[2].nbVoisins = 0; 
	
	for(i=0;i<NBPONTS;i++) {
		if (p->bitmapPonts[i]) { // augmenter mobilités des pions situés sur les iles associées 
			ile1 = topologie[i].ile1; 
			ile2 = topologie[i].ile2;
			if (p->j1[0].ile == ile1) p->j1[0].nbVoisins++; // premier pion j1
			if (p->j1[0].ile == ile2) p->j1[0].nbVoisins++; // premier pion j1
			if (p->j1[1].ile == ile1) p->j1[1].nbVoisins++; // second pion j1
			if (p->j1[1].ile == ile2) p->j1[1].nbVoisins++; // second pion j1
			if (p->j1[2].ile == ile1) p->j1[2].nbVoisins++; // troisième pion j1
			if (p->j1[2].ile == ile2) p->j1[2].nbVoisins++; // troisième pion j1
			
			if (p->j2[0].ile == ile1) p->j2[0].nbVoisins++; // premier pion j2 
			if (p->j2[0].ile == ile2) p->j2[0].nbVoisins++; // premier pion j2
			if (p->j2[1].ile == ile1) p->j2[1].nbVoisins++; // second pion j2
			if (p->j2[1].ile == ile2) p->j2[1].nbVoisins++; // second pion j2
			if (p->j2[2].ile == ile1) p->j2[2].nbVoisins++; // troisième pion j2
			if (p->j2[2].ile == ile2) p->j2[2].nbVoisins++; // troisième pion j2
		}
	}
	
	
	
	// roi est stocké comme troisième pion 
	if (p->j1[0].nbVoisins == 0) p->j1[0].isole = VRAI; else p->j1[0].isole = FAUX;
	if (p->j1[1].nbVoisins == 0) p->j1[1].isole = VRAI; else p->j1[1].isole = FAUX; 
	if (p->j1[2].nbVoisins == 0) p->j1[2].isole = VRAI; else p->j1[2].isole = FAUX; 
	 
	if (p->j2[0].nbVoisins == 0) p->j2[0].isole = VRAI; else p->j2[0].isole = FAUX;
	if (p->j2[1].nbVoisins == 0) p->j2[1].isole = VRAI; else p->j2[1].isole = FAUX;
	if (p->j2[2].nbVoisins == 0) p->j2[2].isole = VRAI; else p->j2[2].isole = FAUX;

	// est-ce le premier ? est-ce le seul ? 
	// => maj doivent être faites avant !!
	
	if (!p->premierRoiBloque) {
		if ((p->j1[2].isole) && (! p->j2[2].isole))  p->premierRoiBloque=ROU;
		if ((p->j2[2].isole) && (! p->j1[2].isole))  p->premierRoiBloque=BLE;
	}
	
}


octet partieFinie(T_Position p) {
	if ((p.j1[0].isole) &&  (p.j1[1].isole) && (p.j1[2].isole)) return VRAI; 
	if ((p.j2[0].isole) && (p.j2[1].isole) && (p.j2[2].isole)) return VRAI; 
	
	return FAUX;
}


T_Score calculerScore(T_Position p) {
	T_Score s={0}; 
	octet nbIsoles1=0; 
	octet nbIsoles2=0; 
	
	// vérif si pos morte ? 
	if (p.premierRoiBloque == ROU) s.bonus2=1; 
	if (p.premierRoiBloque == BLE) s.bonus1=1; 
	
	nbIsoles1 = p.j1[0].isole + p.j1[1].isole + p.j1[2].isole;
	nbIsoles2 = p.j2[0].isole + p.j2[1].isole + p.j2[2].isole;
		 
	if ((nbIsoles1 == 3) && (nbIsoles2 == 3)) {s.j1 = 1;s.j2 = 1;} 
	if ((nbIsoles1 == 3) && (nbIsoles2 < 3)) {s.j1 = 0;s.j2 = 3;} 
	if ((nbIsoles1 < 3) && (nbIsoles2 == 3)) {s.j1 = 3;s.j2 = 0;}  
	return s;
}

void afficherScore(T_Score s) {
	printf("rouges : %hhu (bonus: %hhu)", s.j1, s.bonus1);
	printf(" - bleus : %hhu (bonus: %hhu)\n", s.j2, s.bonus2);  
}

