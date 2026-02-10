#include <iostream>
#include "implementaciones.h"
#include <vector>
#include <fmt/core.h>
#include <omp.h>
#include <immintrin.h>
#include <cmath>
#include <limits>

#define NUM_VECTORES 1000
#define DIMENSION 128
#define NUM_VECTORES_CONSULTA 3

std::vector<float> generar_vectores(int num_vectores, int dimension)
{
    std::vector<float> vectores(num_vectores * dimension);
    for (int i = 0; i < num_vectores * dimension; ++i)
    {
        vectores[i] = static_cast<float>(rand()) / RAND_MAX;
    }
    return vectores;
}

int main()
{

    std::vector<float> vectores = generar_vectores(NUM_VECTORES, DIMENSION);
    std::vector<float> vectores_consulta = generar_vectores(NUM_VECTORES_CONSULTA, DIMENSION);  // Conjunto C: solo 3 vectores
    std::vector<float> distancias_min(NUM_VECTORES, std::numeric_limits<float>::max());
    std::vector<int> indice_cercano(NUM_VECTORES, -1);

    calcular_vectores_indices_cercanos_serial(vectores.data(), vectores_consulta.data(), NUM_VECTORES, NUM_VECTORES_CONSULTA, DIMENSION, distancias_min.data(), indice_cercano.data());
    fmt::print("Resultados del método serial:\n");
    for (int i = 0; i < 10; ++i)
    {
        fmt::print("Vector {}: Índice cercano = {}, Distancia mínima = {}\n", i, indice_cercano[i], distancias_min[i]);
    }

    calcular_vectores_indices_cercanos_simd(vectores.data(), vectores_consulta.data(), NUM_VECTORES, NUM_VECTORES_CONSULTA, DIMENSION, distancias_min.data(), indice_cercano.data());
    fmt::print("Resultados del método SIMD:\n");
    for (int i = 0; i < 10; ++i)
    {
        fmt::print("Vector {}: Índice cercano = {}, Distancia mínima = {}\n", i, indice_cercano[i], distancias_min[i]);
    }

    calcular_vectores_indices_cercanos_omp(vectores.data(), vectores_consulta.data(), NUM_VECTORES, NUM_VECTORES_CONSULTA, DIMENSION, distancias_min.data(), indice_cercano.data());
    fmt::print("Resultados del método OpenMP:\n");
    for (int i = 0; i < 10; ++i)
    {
        fmt::print("Vector {}: Índice cercano = {}, Distancia mínima = {}\n", i, indice_cercano[i], distancias_min[i]);
    }

    return 0;
}
