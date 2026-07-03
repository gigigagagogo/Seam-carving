#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include "readImage.h"
#include <string.h>
#include "shrink.h"
#include "benchmark.h"

void printMenu() {
	printf("*----------------------------*\n");
	printf("* 1) Resize immagine         *\n");
	printf("* 2) Benchmark               *\n");
	printf("* 3) Esci                    *\n");
	printf("*----------------------------*\n");
}

void printResizeMenu() {
	printf("*----------------------------*\n");
	printf("* 1) Resize Standard         *\n");
	printf("* 2) Resize Ottimizzato      *\n");
	printf("*----------------------------*\n");

}

void printMenuBenchmark() {
	printf("*----------------------------*\n");
	printf("* 1) Tempo di esecuzione     *\n");
	printf("* 2) Memoria occupata        *\n");
	printf("*----------------------------*\n");
}

void simulazione(Image *img) {
	while (1) {
		printMenu();
		int x;
		int y;
		printf("Scegli opzione: ");
		scanf("%d", &x);
		printf("\n");
		switch (x) {
			case 1:
				printf("");
				printMenuBenchmark();	
				shrink(img);
				break;
			case 2:
				printMenuBenchmark();
				printf("Scegli opzione: ");
				scanf("%d", &y);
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

int main(int argc, char **argv) {
	if (argc == 1) {
		printf("Specificare percorso immagine\n");
		return 1;
	} else if (argc > 2) {
		printf("Inserire max 1 argomento\n");
		return 1;
	}

	Image img = readImage(argv[1]);
	if (img.rgbPixel == NULL) {
		return 1;
	}

	simulazione(&img);

	free(img.rgbPixel);
	return 0;
}
