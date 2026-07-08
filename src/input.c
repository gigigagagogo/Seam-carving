#include <stdio.h>
#include "input.h"

int leggiIntero(int *valore) {
	if (scanf("%d", valore) == 1) return 1;

	// input non numerico: scarta il resto della riga cosi' il carattere
	// che ha fatto fallire la lettura non resta nel buffer all'infinito
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
	return 0;
}
