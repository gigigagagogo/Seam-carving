#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "alg1.h"
#include "readImage.h"
#include "benchmark.h"
#include <sys/resource.h>

// File usati dai benchmark, condivisi tra benchmarkTempo() e benchmarkMemoria()
static const char *FILE_BENCHMARK[] = {
    "test_benchmark/testLow.jpg",
    "test_benchmark/testMid.jpg",
    "test_benchmark/testHigh.jpg",
    "test_benchmark/testSHigh.jpg",
    "test_benchmark/prova.jpg",
    "test_benchmark/testSSHigh.jpg",
    "test_benchmark/testSSSHigh.jpg"
};
static const int NUM_FILE_BENCHMARK = 7;

void benchmarkTempo() {
    double ris1[7]; // tempi dell'algoritmo standard
    double ris2[7]; // tempi dell'algoritmo ottimizzato

    int numFiles = NUM_FILE_BENCHMARK;

    struct timespec inizio, fine;

    for (int i = 0; i < numFiles; i++) {

        Image img = readImage(FILE_BENCHMARK[i]);
        printf("\n--- Benchmark %d: %s (Dimensioni: %d x %d) ---\n", i, FILE_BENCHMARK[i], img.w, img.h);
        
        int *E = gradientTransform(img);    
        
        clock_gettime(CLOCK_MONOTONIC, &inizio);    
        Val_opt resStd = seamVerticale(E, img.w, img.h);    
        clock_gettime(CLOCK_MONOTONIC, &fine);

        ris1[i] = (fine.tv_sec - inizio.tv_sec) + (fine.tv_nsec - inizio.tv_nsec) / 1e9;
        printf("Tempo Standard: %f secondi\n", ris1[i]);

        clock_gettime(CLOCK_MONOTONIC, &inizio);    
        Val_opt resOpt = seamVerticaleOpt(E, img.w, img.h);    
        clock_gettime(CLOCK_MONOTONIC, &fine);

        ris2[i] = (fine.tv_sec - inizio.tv_sec) + (fine.tv_nsec - inizio.tv_nsec) / 1e9;
        printf("Tempo Ottimizzato: %f secondi\n", ris2[i]);


        free(E);

	if (img.rgbPixel != NULL) {
    		free(img.rgbPixel); 
	}

        if (resStd.M != NULL) { free(resStd.M); free(resStd.P); }
        if (resOpt.M != NULL) { free(resOpt.M); free(resOpt.P); }
    }
    
    printf("\n--- RIASSUNTO TEMPI ---\n");
    for (int i = 0; i < numFiles; i++) {
        printf("%s -> Standard: %.4f s | Ottimizzato: %.4f s\n", FILE_BENCHMARK[i], ris1[i], ris2[i]);
    }
    printf("\n");
}

void benchmarkMemoria() {
    int numFiles = NUM_FILE_BENCHMARK;

    for (int i = 0; i < numFiles; i++) {
        Image img = readImage(FILE_BENCHMARK[i]);
        if (img.w == 0 || img.h == 0) continue;

        long W = img.w;
        long H = img.h;

        long bytes_std = 2L * (W * H) * sizeof(int);
        
        long bytes_opt = (2L * W + (W * H)) * sizeof(int);

        double mb_std = (double)bytes_std / (1024.0 * 1024.0);
        double mb_opt = (double)bytes_opt / (1024.0 * 1024.0);

        printf("File: %-15s | Dim: %4ld x %-4ld | Std: %8.2f MB | Opt: %8.2f MB\n",
               FILE_BENCHMARK[i], W, H, mb_std, mb_opt);

        if (img.rgbPixel != NULL) free(img.rgbPixel);
    }
}

void benchmarkMemoriaSingola(const char *fileName, int ottimizzato) {
    Image img = readImage(fileName);
    if (img.rgbPixel == NULL) {
        fprintf(stderr, "Errore nel caricamento di %s\n", fileName);
        return;
    }

    int *E = gradientTransform(img);
    Val_opt res = ottimizzato ? seamVerticaleOpt(E, img.w, img.h)
                               : seamVerticale(E, img.w, img.h);

    free(E);
    free(img.rgbPixel);
    if (res.M != NULL) {
        free(res.M);
        free(res.P);
    }
}
