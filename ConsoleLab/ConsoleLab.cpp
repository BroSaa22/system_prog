#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <thread> 
#include <chrono>

void myInit(std::vector<int>& vec, int begin, int end) {
    for (int i = begin; i < end; ++i) {
        vec[i] = rand() % 1001;
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    const size_t SIZE = 1000000000; 
    std::vector<int> vec(SIZE);
    srand(static_cast<unsigned int>(time(nullptr)));
    unsigned int numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 1;
    std::cout << "Потоков (ядер): " << numThreads << std::endl;
    size_t chunk = SIZE / numThreads;
    time_t cpu_start = clock();
    auto wall_start = std::chrono::high_resolution_clock::now();
    std::vector<std::thread> threads;
    threads.reserve(numThreads);
    for (unsigned int i = 0; i < numThreads; ++i) {
        size_t begin = i * chunk;
        size_t end;

        if (i == numThreads - 1) {
            end = SIZE;
        }
        else {
            end = begin + chunk;

        }
        threads.emplace_back(myInit, std::ref(vec),
            static_cast<int>(begin),
            static_cast<int>(end));
    }
    for (auto& t : threads) {
        t.join();
    }

    double cpu_elapsed = (clock() - cpu_start) / 1000.0;
    auto wall_end = std::chrono::high_resolution_clock::now();
    double wall_elapsed =
    std::chrono::duration<double>(wall_end - wall_start).count();
    std::cout << "CPU (clock): " << cpu_elapsed << "sek" << std::endl;
    std::cout << "Wall (chrono): " << wall_elapsed << "sek" << std::endl;
    return 0;
   
}