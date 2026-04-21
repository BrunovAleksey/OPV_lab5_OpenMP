#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <omp.h>


int main() {
    setlocale(LC_ALL, "");
    
    const size_t N = 10'000'000'00;
    std::vector<int> arr(N);
    long long sum1 = 0;
    long long sum2 = 0;

    std::cout << "Заполнение массива..." << std::endl;
    for (size_t i = 0; i < N; ++i) {
        arr[i] = i;
    }

    auto start1 = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        sum1 += arr[i];
    }
 
    auto end1 = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::milliseconds>(end1 - start1);

    std::cout << "Прямой метод: " << sum1 << " (" << duration1.count() << " мс)" << std::endl;

    omp_set_num_threads(6);
    auto start2 = std::chrono::high_resolution_clock::now();
    #pragma omp parallel for reduction(+:sum2)
    
    for (int i = 0; i < N; ++i) {
        sum2 += arr[i];
    }

    auto end2 = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::milliseconds>(end2 - start2);

    std::cout << "Парраллельнй метод: " << sum2 << " (" << duration2.count() << " мс)" << std::endl;

    return 0;
}