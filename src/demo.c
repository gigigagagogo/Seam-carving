#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <stdio.h>
#include <stdlib.h>

int compareInt(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void showEdges(int *E, int w, int h) {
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
        	stbi_write_jpg("output.jpg", w, h, 1, G, 90);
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
	
	stbi_write_jpg("output.jpg", w, h, 1, G, 90);
	free(G);
}
