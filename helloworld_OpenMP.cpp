#include <iostream>

int main() {
#ifdef _OPENMP
    std::cout << "Hello World!\n";
    std::cout << "OpenMP activo\n";
#else
    std::cout << "Hello Cruel World!\n";
    std::cout << "OpenMP NO activo\n";
#endif
    return 0;
}