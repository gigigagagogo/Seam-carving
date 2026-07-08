#ifndef SHRINK_H
#define SHRINK_H
#include "alg1.h"
#include "readImage.h"
void rimuoviSeamVerticale(Image *img, Val_opt seamResult);
void rimuoviSeamOrizzontale(Image *img, Val_opt seamResult);
void shrink(Image *img, const char *nomeImmagine);
#endif
