#ifndef READIMAGE_H
#define READIMAGE_H

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct{
	int w;
	int h;
	Pixel *rgbPixel;
} Image;

Image readImage(const char *fileName);

int * gradientTransform(Image img);

#endif
