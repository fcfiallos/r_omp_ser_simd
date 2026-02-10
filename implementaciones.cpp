#include "implementaciones.h"
#include <vector>
#include <omp.h>
#include <immintrin.h>
#include <cmath>
#include <limits>

void calcular_vectores_indices_cercanos_serial(const float *vectores, const float *vectores_consulta,
                                               int num_vectores, int num_vectores_consulta, int dimension,
                                               float *distancias_min, int *indice_cercano)
{
    for (int i = 0; i < num_vectores; ++i)
    {
        distancias_min[i] = std::numeric_limits<float>::max();
        indice_cercano[i] = -1;
        
        for (int k = 0; k < num_vectores_consulta; ++k)
        {
            float distancia = 0.0f;
            for (int j = 0; j < dimension; ++j)
            {
                float diff = vectores[i * dimension + j] - vectores_consulta[k * dimension + j];
                distancia += diff * diff;
            }
            if (distancia < distancias_min[i])
            {
                distancias_min[i] = distancia;
                indice_cercano[i] = k;
            }
        }
    }
}

void calcular_vectores_indices_cercanos_simd(const float *vectores, const float *vectores_consulta,
                                             int num_vectores, int num_vectores_consulta, int dimension,
                                             float *distancias_min, int *indice_cercano)
{
    for (int i = 0; i < num_vectores; ++i)
    {
        distancias_min[i] = std::numeric_limits<float>::max();
        indice_cercano[i] = -1;
        
        for (int k = 0; k < num_vectores_consulta; ++k)
        {
            __m256 distancia_vec = _mm256_setzero_ps();
            int j;
            for (j = 0; j <= dimension - 8; j += 8)
            {
                __m256 vec1 = _mm256_loadu_ps(&vectores[i * dimension + j]);
                __m256 vec2 = _mm256_loadu_ps(&vectores_consulta[k * dimension + j]);
                __m256 diff = _mm256_sub_ps(vec1, vec2);
                distancia_vec = _mm256_add_ps(distancia_vec, _mm256_mul_ps(diff, diff));
            }
            float distancia_array[8];
            _mm256_storeu_ps(distancia_array, distancia_vec);
            float distancia = distancia_array[0] + distancia_array[1] + distancia_array[2] + distancia_array[3] +
                              distancia_array[4] + distancia_array[5] + distancia_array[6] + distancia_array[7];
            for (; j < dimension; ++j)
            {
                float diff = vectores[i * dimension + j] - vectores_consulta[k * dimension + j];
                distancia += diff * diff;
            }
            if (distancia < distancias_min[i])
            {
                distancias_min[i] = distancia;
                indice_cercano[i] = k;
            }
        }
    }
}

void calcular_vectores_indices_cercanos_omp(const float *vectores, const float *vectores_consulta,
                                            int num_vectores, int num_vectores_consulta, int dimension,
                                            float *distancias_min, int *indice_cercano)
{
 int num_threads = omp_get_num_threads();
 int id = omp_get_thread_num();
 int delta = std::ceil(static_cast<float>(num_vectores) / num_threads);
 int inicio = id * delta;
    int fin = std::min(inicio + delta, num_vectores);
    #pragma omp parallel
    {
        for (int i = inicio; i < fin; ++i)
        {
            distancias_min[i] = std::numeric_limits<float>::max();
            indice_cercano[i] = -1;
            
            for (int k = 0; k < num_vectores_consulta; ++k)
            {
                float distancia = 0.0f;
                for (int j = 0; j < dimension; ++j)
                {
                    float diff = vectores[i * dimension + j] - vectores_consulta[k * dimension + j];
                    distancia += diff * diff;
                }
                if (distancia < distancias_min[i])
                {
                    distancias_min[i] = distancia;
                    indice_cercano[i] = k;
                }
            }
        }
    }
}
