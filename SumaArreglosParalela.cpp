#include <iostream>
#include <iomanip>
#include <omp.h>
#include <chrono>

#define N 100000000
#define chunk 100
#define mostrar 10

void imprimeArreglo(float *d);

int main()
{

    // Tiempo inicial
    double inicio;
    // Tiempo final
    double fin;
    float *a = new float[N];
    float *b = new float[N];
    float *c = new float[N];
    int i;
    int pedazos = chunk;

#ifdef _OPENMP
    std::cout << "OpenMP activo\n";
    std::cout << "Sumando Arreglos en Paralelo!\n";
    inicio = omp_get_wtime();
#else
    std::cout << "OpenMP NO activo\n";
    std::cout << "Sumando Arreglos en Serie\n";
    inicio = std::chrono::duration<double>(
        std::chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
#endif

    // Inicializar arreglos
    for (i = 0; i < N; i++)
    {
        a[i] = i * 10.0f;
        b[i] = (i + 3) * 3.7f;
    }

    // Suma
#pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)
    for (i = 0; i < N; i++)
    {
        c[i] = a[i] + b[i];
    }

#ifdef _OPENMP
    fin = omp_get_wtime();
#else
    fin = std::chrono::duration<double>(
        std::chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
#endif

    // Mostrar resultados
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a:\n";
    imprimeArreglo(a);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b:\n";
    imprimeArreglo(b);

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c:\n";
    imprimeArreglo(c);

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Tiempo transcurrido: " << (fin - inicio) << " segundos\n";

    delete[] a;
    delete[] b;
    delete[] c;

    return 0;
}

void imprimeArreglo(float *d)
{
    for (int x = 0; x < mostrar; x++)
    {
        if (x > 0) std::cout << " - ";
        std::cout << d[x];
    }
    std::cout << std::endl;
}
