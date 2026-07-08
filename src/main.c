#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include "readImage.h"
#include <string.h>
#include "shrink.h"
#include "benchmark.h"
#include "input.h"

void printMenu() {
	printf("*----------------------------*\n");
	printf("* 1) Resize immagine         *\n");
	printf("* 2) Benchmark               *\n");
	printf("* 3) Esci                    *\n");
	printf("*----------------------------*\n");
}

void printMenuBenchmark() {
	printf("*----------------------------*\n");
	printf("* 1) Tempo di esecuzione     *\n");
	printf("* 2) Memoria occupata        *\n");
	printf("*----------------------------*\n");
}

void simulazione() {
	while (1) {
		printMenu();
		int x;
		int y;
		printf("Scegli opzione: ");
		if (!leggiIntero(&x)) x = -1;
		printf("\n");
		switch (x) {
			case 1:
				char percorso_immagine[256];
				printf("Specificare percorso immagine: ");
				scanf("%255s", percorso_immagine);
				
				Image img = readImage(percorso_immagine);
				if (img.rgbPixel == NULL) {
					printf("Errore nel caricamento dell'immagine!\n");
				} else {
					shrink(&img, percorso_immagine);
					free(img.rgbPixel);
				}
				break;
			case 2:
				printMenuBenchmark();
				printf("Scegli opzione: ");
				if (!leggiIntero(&y)) y = -1;
				switch (y) {
					case 1:
						benchmarkTempo();
						break;
					case 2:
						benchmarkMemoria();
						break;
					default:
						printf("Input non valido!\n");
						break;
				}
				break;
			case 3:
				printf("Exit!\n");
				return;
			default:
				printf("Input non valido!\n");
				break;
		}
	}
}

// Modalita' non interattiva usata dallo script scripts/run_massif.sh:
// esegue una sola variante dell'algoritmo su un solo file e termina,
// cosi' Valgrind Massif puo' profilare l'heap di un'unica variante
// per volta senza interferenze con l'altra.
int runMassifSingola(int argc, char *argv[]) {
	if (argc != 4 || strcmp(argv[1], "--massif") != 0) return -1;

	if (strcmp(argv[2], "std") == 0) {
		benchmarkMemoriaSingola(argv[3], 0);
		return 0;
	}
	if (strcmp(argv[2], "opt") == 0) {
		benchmarkMemoriaSingola(argv[3], 1);
		return 0;
	}

	fprintf(stderr, "Variante '%s' sconosciuta: usare 'std' oppure 'opt'\n", argv[2]);
	return 1;
}

int main(int argc, char *argv[]) {
	if (argc > 1) {
		return runMassifSingola(argc, argv);
	}

	simulazione();
	return 0;
}
