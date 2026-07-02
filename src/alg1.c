#include <stdio.h>
#include "alg1.h"
#include <stdlib.h>


Val_opt seamVerticale(int *E, int w, int h) {

	Val_opt seamResult;	

	int *Mv = malloc(w * h * sizeof(int));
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
		Mv[0 * w + j] = E[0 * w + j];
		Pv[0 * w + j] = j;
	}

	for (int i = 1; i < h; i++) {
		for (int j = 0; j < w; j++) {
			int min_costo = Mv[(i-1) * w + j];
			int cp = j;

			if (j > 0 && Mv[(i-1) * w + (j-1)] < min_costo) {
				min_costo = Mv[(i-1) * w + (j-1)];
				cp = j - 1;
			}
			if (j < w - 1 && Mv[(i-1) * w + (j+1)] < min_costo) {
				min_costo = Mv[(i-1) * w + (j+1)];
				cp = j + 1;
			}

			Mv[i * w + j] = E[i * w + j] + min_costo;
			Pv[i * w + j] = cp;
		}
	}

	// Trova la colonna con costo minimo nell'ultima riga
	int val_min_finale = Mv[(h-1) * w + 0];
	int col_arrivo = 0;

	for (int j = 1; j < w; j++) {
		if (Mv[(h-1) * w + j] < val_min_finale) {
			val_min_finale = Mv[(h-1) * w + j];
			col_arrivo = j;
		}
	}

	seamResult.val_min = val_min_finale;
	seamResult.arrivo = col_arrivo;
	seamResult.M = Mv;
	seamResult.P = Pv;

	return seamResult;
}


Val_opt seamOrizzontale(int *E, int w, int h) {
	Val_opt seamResult;	

	int *Mo = malloc(w * h * sizeof(int));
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
		Mo[i * w + 0] = E[i * w + 0];
		Po[i * w + 0] = i;
	}

	for (int j = 1; j < w; j++) {
		for (int i = 0; i < h; i++) {
			int min_costo = Mo[i * w + (j-1)];
			int rp = i;
			if (i > 0 && Mo[(i-1) * w + (j-1)] < min_costo) {
				min_costo = Mo[(i-1) * w + (j-1)];
				rp = i - 1;
			}
			if (i < h - 1 && Mo[(i+1) * w + (j-1)] < min_costo) {
				min_costo = Mo[(i+1) * w + (j-1)];
				rp = i + 1;
			}
			Mo[i * w + j] = E[i * w + j] + min_costo;
			Po[i * w + j] = rp;
		}
	}
	// Trova la riga con costo minimo nell'ultima colonna
	int val_min_finale = Mo[0 * w + (w-1)];
	int riga_arrivo = 0;

	for (int i = 1; i < h; i++) {
		if (Mo[i * w + (w-1)] < val_min_finale) {
			val_min_finale = Mo[i * w + (w-1)];
			riga_arrivo = i;
		}
	}

	seamResult.val_min = val_min_finale;
	seamResult.arrivo = riga_arrivo;
	seamResult.M = Mo;
	seamResult.P = Po;

	return seamResult;

}
