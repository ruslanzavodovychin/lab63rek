#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>

// ================= РЕКУРСИВНІ ФУНКЦІЇ =================

// Рекурсивне формування масиву
void generateArrayRecursive(std::vector<int>& arr, int size, int index,
    int minVal, int maxVal) {
    if (index >= size) {
        return;
    }
    arr.push_back(minVal + std::rand() % (maxVal - minVal + 1));
    generateArrayRecursive(arr, size, index + 1, minVal, maxVal);
}

// Рекурсивне виведення масиву
void printArrayRecursive(const std::vector<int>& arr, size_t index) {
    if (index >= arr.size()) {
        return;
    }
    std::cout << std::setw(5) << arr[index];
    printArrayRecursive(arr, index + 1);
}

// Заголовкова функція виведення
void printArray(const std::vector<int>& arr) {
    std::cout << "[ ";
    printArrayRecursive(arr, 0);
    std::cout << " ]\n";
}

// Рекурсивний пошук найбільшого парного
int findMaxEvenRecursive(const std::vector<int>& arr, size_t index) {
    if (index >= arr.size()) {
        return std::numeric_limits<int>::min();
    }

    int maxRest = findMaxEvenRecursive(arr, index + 1);

    if (arr[index] % 2 == 0) {
        return std::max(arr[index], maxRest);
    }
    return maxRest;
}

// Перевірка наявності парного (щоб відрізнити від MIN)
bool hasEvenRecursive(const std::vector<int>& arr, size_t index) {
    if (index >= arr.size()) {
        return false;
    }
    if (arr[index] % 2 == 0) {
        return true;
    }
    return hasEvenRecursive(arr, index + 1);
}

// Рекурсивна заміна першого входження maxEven на 0
bool replaceMaxEvenWithZeroRecursive(std::vector<int>& arr, size_t index, int maxEven) {
    if (index >= arr.size()) {
        return false;
    }
    if (arr[index] == maxEven) {
        arr[index] = 0;
        return true;
    }
    return replaceMaxEvenWithZeroRecursive(arr, index + 1, maxEven);
}

// ================= ГОЛОВНА ФУНКЦІЯ =================

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    const int N = 10;
    const int MIN_VAL = -20;
    const int MAX_VAL = 30;

    std::vector<int> a;

    // 1. Сформувати масив
    generateArrayRecursive(a, N, 0, MIN_VAL, MAX_VAL);

    // 2. Вивести масив
    std::cout << "Початковий масив:\n";
    printArray(a);

    // 3. Пошук найбільшого парного
    if (hasEvenRecursive(a, 0)) {
        int maxEven = findMaxEvenRecursive(a, 0);
        std::cout << "Найбільший парний елемент: " << maxEven << "\n";

        // 4. Модифікація масиву
        replaceMaxEvenWithZeroRecursive(a, 0, maxEven);

        // 5. Вивести модифікований масив
        std::cout << "Модифікований масив:\n";
        printArray(a);
    }
    else {
        std::cout << "Парних елементів не знайдено.\n";
    }

    return 0;
}
