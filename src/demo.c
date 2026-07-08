#include "readImage.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <stdio.h>
#include <stdlib.h>

int compareInt(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}
void salvaImmagine(Image *img, const char *filename) {
	stbi_write_jpg(filename, img->w, img->h, 3, img->rgbPixel, 90);
}

void showEdges(int *E, int w, int h, const char *outPath) {
	int *temp = malloc(w * h * sizeof(int));
	
	if (temp == NULL) {
		printf("Errore in allocazione di memoria!\n");
		return ;
	}

	int d = w * h;

	for (int i = 0; i < d; i++) {
		temp[i] = E[i];
	}

	qsort(temp, d, sizeof(int), compareInt);
	int min = temp[0];
	int sogliaMax = (int)(0.95 * (d-1));
	int max = temp[sogliaMax];

	free(temp);

	unsigned char *G = malloc(w * h * sizeof(unsigned char));
	
	if (G == NULL) {
		printf("Errore in allocazione di memoria!\n");
		return ;
	}

	if (max == min) {
     		for (int i = 0; i < d; i++) G[i] = 0;
        	stbi_write_jpg(outPath, w, h, 1, G, 90);
		free(G);
		return;
    	}

	for (int i = 0; i < d; i++) {
        	if (E[i] >= max) {
            		G[i] = 255;
        	} else {
            		G[i] = (unsigned char)(((float)(E[i] - min) / (max - min)) * 255);
        	}
    	}
	
	stbi_write_jpg(outPath, w, h, 1, G, 90);
	free(G);
}
void showVerticalSeam(Image img, int *opt, const char *outPath) {
	int n = img.w * img.h;

	Pixel *S = malloc(n * sizeof(Pixel));
	if (S == NULL) {
		printf("Errore di allocazione in memoria!\n");
		return;
	}

	for (int j = 0; j < img.h; j++) {
		for (int i = 0; i < img.w; i++) {
			int pixelIndex = j * img.w + i;
			S[pixelIndex].r = img.rgbPixel[pixelIndex].r;
			S[pixelIndex].g = img.rgbPixel[pixelIndex].g;
			S[pixelIndex].b = img.rgbPixel[pixelIndex].b;
		}
	}

	for (int riga = img.h - 1; riga >= 0; riga--) {
		int pixelIndex = riga * img.w + opt[riga];
			S[pixelIndex].r = 255;
			S[pixelIndex].g = 0;
			S[pixelIndex].b = 0;

	}

	stbi_write_jpg(outPath, img.w, img.h, 3, S, 90);
	free(S);
}
