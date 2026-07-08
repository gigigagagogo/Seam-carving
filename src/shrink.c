#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "alg1.h"
#include "alg2.h"
#include "stb_image.h"
#include "readImage.h"
#include "demo.h"
#include "shrink.h"
#include "input.h"

static void nomeBaseSenzaEstensione(const char *path, char *out, size_t outSize) {
	const char *base = path;
	for (const char *p = path; *p != '\0'; p++) {
		if (*p == '/' || *p == '\\') base = p + 1;
	}

	const char *dot = strrchr(base, '.');
	size_t len = dot ? (size_t)(dot - base) : strlen(base);
	if (len >= outSize) len = outSize - 1;

	memcpy(out, base, len);
	out[len] = '\0';
}

static void creaCartellaOutputTest(const char *nomeImmagine, char *dirPath, size_t dirPathSize) {
	char baseName[128];
	nomeBaseSenzaEstensione(nomeImmagine, baseName, sizeof(baseName));

	mkdir("test", 0755);
	mkdir("test/output", 0755);
	snprintf(dirPath, dirPathSize, "test/output/%s", baseName);
	mkdir(dirPath, 0755);
}

// --- FUNZIONE CROSS-PLATFORM PER APRIRE LE IMMAGINI ---
void apri_immagine(const char* filename) {
    size_t len = strlen(filename);
    char *quoted;
    char *comando;

#ifdef _WIN32
    quoted = malloc(len * 2 + 3);
    if (quoted == NULL) return;

    size_t j = 0;
    quoted[j++] = '"';
    for (size_t i = 0; i < len; i++) {
        if (filename[i] == '"') {
            quoted[j++] = '"'; quoted[j++] = '"';
        } else {
            quoted[j++] = filename[i];
        }
    }
    quoted[j++] = '"';
    quoted[j] = '\0';

    comando = malloc(j + 32);
    if (comando == NULL) { free(quoted); return; }
    sprintf(comando, "explorer.exe %s", quoted);
#else
    quoted = malloc(len * 4 + 3);
    if (quoted == NULL) return;

    size_t j = 0;
    quoted[j++] = '\'';
    for (size_t i = 0; i < len; i++) {
        if (filename[i] == '\'') {
            quoted[j++] = '\''; quoted[j++] = '\\'; quoted[j++] = '\''; quoted[j++] = '\'';
        } else {
            quoted[j++] = filename[i];
        }
    }
    quoted[j++] = '\'';
    quoted[j] = '\0';

    comando = malloc(j * 2 + 64);
    if (comando == NULL) { free(quoted); return; }
#ifdef __APPLE__
    sprintf(comando, "open %s", quoted);
#else
    sprintf(comando, "xdg-open %s 2>/dev/null || explorer.exe %s 2>/dev/null", quoted, quoted);
#endif
#endif

    system(comando);
    free(quoted);
    free(comando);
}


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

void shrink(Image *img, const char *nomeImmagine) {
	char dirPath[256];
	creaCartellaOutputTest(nomeImmagine, dirPath, sizeof(dirPath));

	char pathEdges[300], pathSeam[300], pathRisultato[300];
	snprintf(pathEdges, sizeof(pathEdges), "%s/edges.jpg", dirPath);
	snprintf(pathSeam, sizeof(pathSeam), "%s/seam.jpg", dirPath);
	snprintf(pathRisultato, sizeof(pathRisultato), "%s/risultato.jpg", dirPath);

	apri_immagine(nomeImmagine);

	int continua = 1;

	while (continua) {
		printf("Dimensione attuale dell'immagine: %d x %d pixel\n", img->w, img->h);
		printf("Di quanto vuoi ridimensionare l'immagine sull'asse x?\n");
		int x;
		if (!leggiIntero(&x)) x = -1;
		printf("Di quanto vuoi ridimensionare l'immagine sull'asse y?\n");
		int y;
		if (!leggiIntero(&y)) y = -1;

		if (x < 0 || x >= img->w) {
			printf("Valore sulle x non valido!\n");
			return;
		}
		if (y < 0 || y >= img->h) {
			printf("Valore sulle y non valido!\n");
			return;
		}

		int *E_demo = gradientTransform(*img);
		showEdges(E_demo, img->w, img->h, pathEdges);

		apri_immagine(pathEdges);

		Val_opt seamDemo = seamVerticale(E_demo, img->w, img->h);
		int *optDemo = buildOptValVertical(seamDemo, img->w, img->h);
		showVerticalSeam(*img, optDemo, pathSeam);

		apri_immagine(pathSeam);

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
					free(seamVert.M); free(seamVert.P);
					free(seamOrr.M); free(seamOrr.P);
				} else {
					rimuoviSeamOrizzontale(img, seamOrr);
					rimosse_y++;
					free(seamVert.M); free(seamVert.P);
					free(seamOrr.M); free(seamOrr.P);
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

		salvaImmagine(img, pathRisultato);

		apri_immagine(pathRisultato);

		printf("Vuoi continuare a ridimensionare questa immagine? (s/n)\n");
		char risposta[8];
		scanf("%7s", risposta);
		continua = (risposta[0] == 's' || risposta[0] == 'S');
	}
}
