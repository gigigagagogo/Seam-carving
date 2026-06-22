#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include "readImage.h"

int main(int argc, char **argv){
	if (argc == 1) {
		printf("Specificare percorso immagine\n");
		return 1;
	}else if(argc > 2){
		printf("Inserire max 1 argomento\n");
		return 1;
	}
	gradientTransform(readImage(argv[1]));
}
