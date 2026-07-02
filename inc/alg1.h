#ifndef ALG1_H
#define ALG1_H

typedef struct {
	int val_min;
	int arrivo;
	int *M;
	int *P;
}Val_opt;

Val_opt seamVerticale(int *E, int w, int h);
Val_opt seamVerticaleOpt(int *E, int w, int h);
Val_opt seamOrizzontale(int *E, int w, int h);
Val_opt seamOrizzontaleOpt(int *E, int w, int h);
#endif

