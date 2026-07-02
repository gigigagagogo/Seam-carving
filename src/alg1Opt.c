#include <stdio.h>
#include <stdlib.h>
#include "alg1.h"

Val_opt seamVerticaleOpt(int *E, int w, int h) {

	Val_opt seamResult;	

	int *Mv = malloc(2 * w * sizeof(int));
	int *Pv = malloc(w * h * sizeof(int));
	
	if (Mv == NULL || Pv == NULL) {
		printf("Errore in allocazione di memoria!\n");
		free(Mv);
		free(Pv);
		seamResult.val_min = -1;
		seamResult.arrivo = -1;
		seamResult.M = NULL;
		seamResult.P = NULL;
		return seamResult;
	}

	for (int j = 0; j < w; j++) {
		Mv[(0 % 2) * w + j] = E[0 * w + j];
		Pv[0 * w + j] = j;
	}

	for (int i = 1; i < h; i++) {
		int curr = i % 2;
		int prev = (i - 1) % 2;

		for (int j = 0; j < w; j++) {
			int min_costo = Mv[prev * w + j];
			int cp = j;

			if (j > 0 && Mv[prev * w + (j-1)] < min_costo) {
				min_costo = Mv[prev * w + (j-1)];
				cp = j - 1;
			}
			if (j < w - 1 && Mv[prev * w + (j+1)] < min_costo) {
				min_costo = Mv[prev * w + (j+1)];
				cp = j + 1;
			}

			Mv[curr * w + j] = E[i * w + j] + min_costo;
			Pv[i * w + j] = cp;
		}
	}

	int ultima = (h - 1) % 2;
	int val_min_finale = Mv[ultima * w + 0];
	int col_arrivo = 0;

	for (int j = 1; j < w; j++) {
		if (Mv[ultima * w + j] < val_min_finale) {
			val_min_finale = Mv[ultima * w + j];
			col_arrivo = j;
		}
	}

	seamResult.val_min = val_min_finale;
	seamResult.arrivo = col_arrivo;
	seamResult.M = Mv; 
	seamResult.P = Pv;

	return seamResult;
}

Val_opt seamOrizzontaleOpt(int *E, int w, int h) {

	Val_opt seamResult;    

    	int *Mo = malloc(2 * h * sizeof(int));
    	int *Po = malloc(w * h * sizeof(int));
    
    	if (Mo == NULL || Po == NULL) {
        	printf("Errore in allocazione di memoria!\n");
        	free(Mo);
        	free(Po);
        	seamResult.val_min = -1;
        	seamResult.arrivo = -1;
        	seamResult.M = NULL;
        	seamResult.P = NULL;
        	return seamResult;
    	}

    	for (int i = 0; i < h; i++) {
        	Mo[0 * h + i] = E[i * w + 0];
        	Po[i * w + 0] = i;
    	}

    	for (int j = 1; j < w; j++) {
        
		int curr = j % 2;        
        	int prev = (j - 1) % 2;
	
		for (int i = 0; i < h; i++) {
            
            		int min_costo = Mo[prev * h + i];
            		int rp = i;
	
            		if (i > 0 && Mo[prev * h + (i - 1)] < min_costo) {
                		min_costo = Mo[prev * h + (i - 1)];
                		rp = i - 1;
            		}
        
			if (i < h - 1 && Mo[prev * h + (i + 1)] < min_costo) {
        			min_costo = Mo[prev * h + (i + 1)];
                		rp = i + 1;
            		}

            		Mo[curr * h + i] = E[i * w + j] + min_costo;
            		Po[i * w + j] = rp;
        	}	
    	}

    	int ultima = (w - 1) % 2;
    	int val_min_finale = Mo[ultima * h + 0];
    	int riga_arrivo = 0;

    	for (int i = 1; i < h; i++) {
        	if (Mo[ultima * h + i] < val_min_finale) {
            		val_min_finale = Mo[ultima * h + i];
            		riga_arrivo = i;
        	}
    	}

    	seamResult.val_min = val_min_finale;
    	seamResult.arrivo = riga_arrivo;
    	seamResult.M = Mo;  
    	seamResult.P = Po;

    	return seamResult;
}
