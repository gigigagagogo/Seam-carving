#ifndef BENCHMARK_H
#define BENCHMARK_H

void benchmarkTempo();
void benchmarkMemoria();

// Esegue UNA sola variante dell'algoritmo (std oppure ottimizzata) su un
// singolo file e poi termina: pensata per essere lanciata come processo
// a se stante sotto Valgrind Massif, cosi' da isolare la misura heap di
// ciascuna variante senza contaminazioni tra l'una e l'altra.
void benchmarkMemoriaSingola(const char *fileName, int ottimizzato);


#endif
