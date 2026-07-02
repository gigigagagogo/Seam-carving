#include <time.h>
#include <stdio.h>
#include <stdlib.h> 
#include "alg1.h"
#include "readImage.h"
#include "benchmark.h"
#include <sys/resource.h>

void benchmarkTempo() {
    double ris1[7]; // tempi dell'algoritmo standard
    double ris2[7]; // tempi dell'algoritmo ottimizzato
    
    const char *nameFile[] = {"testLow.jpg", "testMid.jpg", "testHigh.jpg", "testSHigh.jpg", "prova.jpg", "testSSHigh.jpg", "testSSSHigh.jpg"};
    int numFiles = 7;
    
    struct timespec inizio, fine;

    for (int i = 0; i < numFiles; i++) {
        
        Image img = readImage(nameFile[i]);
        printf("\n--- Benchmark %d: %s (Dimensioni: %d x %d) ---\n", i, nameFile[i], img.w, img.h);
        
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
        printf("%s -> Standard: %.4f s | Ottimizzato: %.4f s\n", nameFile[i], ris1[i], ris2[i]);
    }
    printf("\n");
}

void benchmarkMemoria() {

        const char *nameFile[] = {"testLow.jpg", "testMid.jpg", "testHigh.jpg", "testSHigh.jpg", "prova.jpg", "testSSHigh.jpg", "testSSSHigh.jpg"};


    int numFiles = 7;

    for (int i = 0; i < numFiles; i++) {
        Image img = readImage(nameFile[i]);
        if (img.w == 0 || img.h == 0) continue;

        long W = img.w;
        long H = img.h;

        long bytes_std = 2L * (W * H) * sizeof(int);
        
        long bytes_opt = (2L * W + (W * H)) * sizeof(int);

        double mb_std = (double)bytes_std / (1024.0 * 1024.0);
        double mb_opt = (double)bytes_opt / (1024.0 * 1024.0);

        printf("File: %-15s | Dim: %4ld x %-4ld | Std: %8.2f MB | Opt: %8.2f MB\n", 
               nameFile[i], W, H, mb_std, mb_opt);

        if (img.rgbPixel != NULL) free(img.rgbPixel);
    }
}
