#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>
#include "alg2.h"
#include "alg1.h"

int *buildOptValVertical(Val_opt seamResult, int w, int h) {
	int *Seam = malloc(h * sizeof(int));
	if (Seam == NULL) {
		printf("Errore in allocazione di memoria!\n");
		return Seam;
	}
	int col_corrente = seamResult.arrivo;
	for (int i = h - 1; i >= 0; i--) {
		Seam[i] = col_corrente;
	
		if (i > 0) {
			col_corrente = seamResult.P[i * w + col_corrente];
		}		

	}
	return Seam;
}

int *buildOptValOrizzontal(Val_opt seamResult, int w, int h) {
	int *Seam = malloc(w * sizeof(int));
	if (Seam == NULL) {
		printf("Errore in allocazione di memoria!\n");
		return Seam;
	}
	int riga_corrente = seamResult.arrivo;
	for (int j = w - 1; j >= 0; j--) {
		Seam[j] = riga_corrente;
	
		if (j > 0) {
			riga_corrente = seamResult.P[riga_corrente * w + j];
		}		

	}
	return Seam;
}
