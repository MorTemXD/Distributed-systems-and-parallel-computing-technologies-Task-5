#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>

void print_vector(const std::vector<int>& vec) {
    std::cout << "[ ";
    for (int val : vec) {
        std::cout << val << " ";
    }
    std::cout << "]" << std::endl;
}

void task1() {
    int n_task1 = 9;
    std::cout << "====================================================================\n";
    std::cout << "## Завдання 1: Код з прикладу та його результат ##\n";
    std::cout << "====================================================================\n\n";
    std::cout << "Запускаємо паралельний цикл for з n = " << n_task1 << " ітерацій.\n";
    std::cout << "Результат виконання:\n\n";

#pragma omp parallel
    {
#pragma omp for
        for (int i_task1 = 0; i_task1 < n_task1; ++i_task1) {
#pragma omp critical
            std::cout << "Потік " << omp_get_thread_num() << " виконує ітерацію " << i_task1 << std::endl;
        }
    }
}

void task2() {
    int n_task2 = 12;
    std::vector<int> a(n_task2);
    srand(static_cast<unsigned int>(time(NULL)));

    std::cout << "\n====================================================================\n";
    std::cout << "## Завдання 2: Програма з #pragma omp for та пояснення ##\n";
    std::cout << "====================================================================\n\n";
    std::cout << "Створено вектор 'a' розміром " << n_task2 << ". Ініціалізуємо його паралельно.\n";

#pragma omp parallel for
    for (int j = 0; j < n_task2; ++j) {
        a[j] = rand() % 100;
#pragma omp critical
        std::cout << "Потік " << omp_get_thread_num() << " ініціалізував a[" << j << "] = " << a[j] << std::endl;
    }

    std::cout << "\nРезультат - ініціалізований вектор:\n";
    print_vector(a);
}

int main() {
    task1();
    task2();
    return 0;
}