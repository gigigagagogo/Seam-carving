#ifndef DEMO_H
#define DEMO_H

#include "readImage.h"
int compareInt(const void *a, const void *b);
void showEdges(int *E, int w, int h, const char *outPath);
void showVerticalSeam(Image img, int *opt, const char *outPath);
void salvaImmagine(Image *img, const char *filename);
#endif


