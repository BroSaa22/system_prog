#include <iostream>                  // Подключение библиотеки для ввода/вывода (std::cout, std::endl)
#include <vector>                    // Подключение библиотеки для работы с динамическим массивом std::vector
#include <cstdlib>                   // Подключение функций общего назначения: rand(), srand()
#include <ctime>                     // Подключение функций работы со временем: time(), clock()
#include <clocale>                   // Подключение функций локализации: setlocale()
#include <thread>                    // Подключение библиотеки для работы с потоками std::thread
#include <chrono>                    // Подключение библиотеки для измерения времени (high_resolution_clock, duration)

void myInit(std::vector<int>& vec, int begin, int end) {  // Функция инициализации части вектора случайными числами (по ссылке, чтобы не копировать)
    for (int i = begin; i < end; ++i) {                   // Проход по диапазону индексов [begin, end)
        vec[i] = rand() % 1001;                           // Заполнение элемента случайным числом в диапазоне [0, 1000]
    }                                                     // Конец цикла for
}                                                         // Конец функции myInit

int main()                                                // Точка входа программы
{                                                         // Начало тела main
    setlocale(LC_ALL, "Russian");                         // Установка русской локали для корректного вывода кириллицы
    const size_t SIZE = 1000000000;                       // Объявление константы размера вектора — 1 миллиард элементов
    std::vector<int> vec(SIZE);                           // Создание вектора из SIZE целых чисел (выделяется ~4 ГБ памяти)
    srand(static_cast<unsigned int>(time(nullptr)));      // Инициализация генератора случайных чисел текущим временем
    unsigned int numThreads = std::thread::hardware_concurrency();  // Получение количества аппаратных потоков (ядер CPU)
    if (numThreads == 0) numThreads = 1;                  // Защита: если функция вернула 0, используем 1 поток
    std::cout << "Потоков (ядер): " << numThreads << std::endl;  // Вывод количества используемых потоков
    size_t chunk = SIZE / numThreads;                     // Вычисление размера блока данных на один поток (целочисленное деление)
    time_t cpu_start = clock();                           // Засечка процессорного времени до начала параллельной работы
    auto wall_start = std::chrono::high_resolution_clock::now();  // Засечка реального (wall-clock) времени до начала работы
    std::vector<std::thread> threads;                     // Вектор для хранения объектов потоков
    threads.reserve(numThreads);                          // Резервирование памяти под numThreads элементов (без реаллокаций)
    for (unsigned int i = 0; i < numThreads; ++i) {       // Цикл создания потоков по числу ядер
        size_t begin = i * chunk;                         // Начальный индекс блока для i-го потока
        size_t end;                                       // Объявление переменной конечного индекса блока

        if (i == numThreads - 1) {                        // Если это последний поток...
            end = SIZE;                                   // ...то он обрабатывает всё до конца (компенсация остатка от деления)
        }                                                 // Конец if
        else {                                            // Иначе для остальных потоков...
            end = begin + chunk;                          // ...конец = начало + размер блока
        }                                                 // Конец else
        threads.emplace_back(myInit, std::ref(vec),       // Создание потока: myInit(vec, begin, end); std::ref — передача вектора по ссылке
            static_cast<int>(begin),                      // Приведение begin к int (соответствие сигнатуре myInit)
            static_cast<int>(end));                       // Приведение end к int
    }                                                     // Конец цикла создания потоков
    for (auto& t : threads) {                             // Проход по всем созданным потокам
        t.join();                                         // Ожидание завершения каждого потока (синхронизация)
    }                                                     // Конец цикла join

    double cpu_elapsed = (clock() - cpu_start) / 1000.0;  // Вычисление процессорного времени в секундах (clock() возвращает тики, CLOCKS_PER_SEC = 1000)
    auto wall_end = std::chrono::high_resolution_clock::now();  // Засечка реального времени после завершения всех потоков
    double wall_elapsed =                                 // Вычисление реального времени...
        std::chrono::duration<double>(wall_end - wall_start).count();  // ...в секундах как double
    std::cout << "CPU (clock): " << cpu_elapsed << "sek" << std::endl;   // Вывод суммарного процессорного времени всех потоков
    std::cout << "Wall (chrono): " << wall_elapsed << "sek" << std::endl; // Вывод реального (настенного) времени выполнения
    return 0;                                             // Успешное завершение программы
    // (пустая строка)
}                                                         // Конец функции main
