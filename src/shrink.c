#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alg1.h"
#include "alg2.h"
#include "stb_image.h"
#include "readImage.h"
#include "demo.h"
#include "shrink.h"

// --- FUNZIONE CROSS-PLATFORM PER APRIRE LE IMMAGINI ---
void apri_immagine(const char* filename) {
    char comando[256];
#ifdef _WIN32
    // Se compilato su Windows Nativo (MinGW)
    sprintf(comando, "explorer.exe %s", filename);
#elif __APPLE__
    // Se compilato su macOS
    sprintf(comando, "open %s", filename);
#else
    // Se compilato su Linux o WSL. 
    // L'operatore '||' in Bash significa: "Se il primo comando fallisce, prova il secondo".
    // I '2>/dev/null' nascondono gli avvisi di errore brutti nel terminale.
    sprintf(comando, "xdg-open %s 2>/dev/null || explorer.exe %s 2>/dev/null", filename, filename);
#endif
    system(comando);
}
// ------------------------------------------------------


void rimuoviSeamVerticale(Image *img, Val_opt seamResult) {
	int w = img->w;
	int h = img->h;

	int *Seam = buildOptValVertical(seamResult, w, h);
	if (Seam == NULL) return;

	Pixel *newPixel = malloc((w - 1) * h * sizeof(Pixel));
	if (newPixel == NULL) {
		printf("Errore in allocazione di memoria!\n");
		free(Seam);
		return;
	}

	for (int riga = 0; riga < h; riga++) {
		int col_scarto = Seam[riga];
		int new_col = 0;
		for (int col = 0; col < w; col++) {
			if (col == col_scarto) continue;
			newPixel[riga * (w - 1) + new_col] = img->rgbPixel[riga * w + col];
			new_col++;
		}
	}

	free(Seam);
	free(img->rgbPixel);
	img->rgbPixel = newPixel;
	img->w = w - 1;
}

void rimuoviSeamOrizzontale(Image *img, Val_opt seamResult) {
	int w = img->w;
	int h = img->h;

	int *Seam = buildOptValOrizzontal(seamResult, w, h);
	if (Seam == NULL) return;

	Pixel *newPixel = malloc(w * (h - 1) * sizeof(Pixel));
	if (newPixel == NULL) {
		printf("Errore in allocazione di memoria!\n");
		free(Seam);
		return;
	}

	for (int col = 0; col < w; col++) {
		int riga_scarto = Seam[col];
		int new_riga = 0;
		for (int riga = 0; riga < h; riga++) {
			if (riga == riga_scarto) continue;
			newPixel[new_riga * w + col] = img->rgbPixel[riga * w + col];
			new_riga++;
		}
	}

	free(Seam);
	free(img->rgbPixel);
	img->rgbPixel = newPixel;
	img->h = h - 1;
}

void shrink(Image *img) {
	printf("Dimensione attuale dell'immagine: %d x %d pixel\n", img->w, img->h);
	printf("Di quanto vuoi ridimensionare l'immagine sull'asse x?\n");
	int x;
	scanf("%d", &x);
	printf("Di quanto vuoi ridimensionare l'immagine sull'asse y?\n");
	int y;
	scanf("%d", &y);

	if (x < 0 || x >= img->w) {
		printf("Valore sulle x non valido!\n");
		return;
	}
	if (y < 0 || y >= img->h) {
		printf("Valore sulle y non valido!\n");
		return;
	}

	// Utilizzo della nuova funzione OS-aware
	apri_immagine("test.jpg");

	int *E_demo = gradientTransform(*img);
	showEdges(E_demo, img->w, img->h);
	
	apri_immagine("output.jpg");

	Val_opt seamDemo = seamVerticale(E_demo, img->w, img->h);
	int *optDemo = buildOptValVertical(seamDemo, img->w, img->h);
	showVerticalSeam(*img, optDemo);
	
	apri_immagine("output2.jpg");

	free(E_demo); free(seamDemo.M); free(seamDemo.P); free(optDemo);

	int rimosse_x = 0;
	int rimosse_y = 0;

	while (rimosse_x < x || rimosse_y < y) {
		int *E = gradientTransform(*img);

		int fatto_x = (rimosse_x >= x);
		int fatto_y = (rimosse_y >= y);

		if (!fatto_x && !fatto_y) {
			Val_opt seamVert = seamVerticale(E, img->w, img->h);
			Val_opt seamOrr = seamOrizzontale(E, img->w, img->h);

			if (seamVert.val_min <= seamOrr.val_min) {
				rimuoviSeamVerticale(img, seamVert);
				rimosse_x++;
				free(seamOrr.M); free(seamOrr.P);
			} else {
				rimuoviSeamOrizzontale(img, seamOrr);
				rimosse_y++;
				free(seamVert.M); free(seamVert.P);
			}
		} else if (!fatto_x) {
			Val_opt seamVert = seamVerticale(E, img->w, img->h);
			rimuoviSeamVerticale(img, seamVert);
			rimosse_x++;
			free(seamVert.M); free(seamVert.P);
		} else {
			Val_opt seamOrr = seamOrizzontale(E, img->w, img->h);
			rimuoviSeamOrizzontale(img, seamOrr);
			rimosse_y++;
			free(seamOrr.M); free(seamOrr.P);
		}

		free(E);
	}

	printf("Ridimensionamento completato: nuova dimensione %d x %d\n", img->w, img->h);

	salvaImmagine(img, "output3.jpg");
	
	apri_immagine("output3.jpg");
}
