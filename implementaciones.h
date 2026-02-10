#ifndef IMPLEMENTACIONES_H
#define IMPLEMENTACIONES_H
#include <vector>

void calcular_vectores_indices_cercanos_serial(const float *vectores, const float *vectores_consulta,
                                               int num_vectores, int num_vectores_consulta, int dimension,
                                               float *distancias_min, int *indice_cercano);
void calcular_vectores_indices_cercanos_simd(const float *vectores, const float *vectores_consulta,
                                             int num_vectores, int num_vectores_consulta, int dimension,
                                             float *distancias_min, int *indice_cercano);
void calcular_vectores_indices_cercanos_omp(const float *vectores, const float *vectores_consulta,
                                            int num_vectores, int num_vectores_consulta, int dimension,
                                            float *distancias_min, int *indice_cercano);
#endif // IMPLEMENTACIONES_H