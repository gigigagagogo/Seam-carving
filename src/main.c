#include "alg1.h"
#include "alg2.h"
#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include "readImage.h"
#include <demo.h>

int main(int argc, char **argv){
	if (argc == 1) {
		printf("Specificare percorso immagine\n");
		return 1;
	}else if(argc > 2){
		printf("Inserire max 1 argomento\n");
		return 1;
	}

	Image img = readImage(argv[1]);
	int *E = gradientTransform(img);

	Val_opt seamResult = seamVerticale(E, img.w, img.h);	
	
	int *Seam = buildOptValVertical(seamResult, img.w, img.h);

	for (int i = 0; i < img.h; i++) {
		printf ("%d\n", Seam[i]);
	}

	showEdges(E, img.w, img.h);
	showVerticalSeam(img, Seam);
	system("xdg-open test.jpg");
	system("xdg-open output.jpg");
	system("xdg-open output2.jpg");

}
