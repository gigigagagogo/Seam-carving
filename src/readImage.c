#include "readImage.h"
#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>

Image readImage(const char *imageName) {
	Image img;
	img.w = 0;
	img.h = 0;
	img.rgbPixel = NULL;

	int channels = 3;

	unsigned char *raw_image = stbi_load(imageName, &img.w, &img.h, &channels, 3);

	if (raw_image == NULL) {
		printf("Impossibile aprire l'immagine!\n");
		return img;
	}

	img.rgbPixel = (Pixel *) malloc(img.w * img.h * sizeof(Pixel));

	if (img.rgbPixel == NULL) {
		printf("Errore durante allocazione di memoria!\n");
		stbi_image_free(raw_image);
		return img;

	}

	for (int j = 0; j < img.h; j++) {
		for (int i = 0; i < img.w; i++) {

			int pixelIndex = j * img.w + i;
        		int rawIndex = pixelIndex * 3;

        		img.rgbPixel[pixelIndex].r = raw_image[rawIndex + 0];
        		img.rgbPixel[pixelIndex].g = raw_image[rawIndex + 1];
        		img.rgbPixel[pixelIndex].b = raw_image[rawIndex + 2];

			// printf("pos [%d, %d] : [%d, %d, %d]\n", j, i, img.rgbPixel[j * img.w + i].r, img.rgbPixel[j * img.w + i].g, img.rgbPixel[j * img.w + i].b);
		}
	}

	stbi_image_free(raw_image);

	return img;
}

int * gradientTransform(Image img) {
	int *E = malloc(img.w * img.h * sizeof(int));
	
	if (E == NULL) {
		printf("Errore in allocazione di memoria!\n");
		return E;
	}

	int Sx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
	int Sy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

	for (int j = 0; j < img.h; j++) {
		for (int i = 0; i < img.w; i++) {
			int gxR = 0, gxG = 0, gxB = 0;
			int gyR = 0, gyG = 0, gyB = 0;

			for (int ky = -1; ky <= 1; ky++) {
				for (int kx = -1; kx <= 1; kx++) {
					int ny = j + ky;
					int nx = i + kx;

					// Controllo se sono al bordo cosi copio le colonne adiacenti
					if (ny < 0) ny = 0;
					if (ny >= img.h) ny = img.h - 1;
					if (nx < 0) nx = 0;
					if (nx >= img.w) nx = img.w - 1;

					Pixel p = img.rgbPixel[ny * img.w + nx];
					int sxVal = Sx[ky + 1][kx + 1];
					int syVal = Sy[ky + 1][kx + 1];

					gxR += sxVal * p.r;
					gxG += sxVal * p.g;
					gxB += sxVal * p.b;

					gyR += syVal * p.r;
					gyG += syVal * p.g;
					gyB += syVal * p.b;
				}
			}
			int er = abs(gxR) + abs(gyR);
			int eg = abs(gxG) + abs(gyG);
			int eb = abs(gxB) + abs(gyB);

			E[j * img.w + i] = er + eg + eb;
			// printf("[%d]\n", E[j*img.w+i]);
}
	}

	return E;

}
