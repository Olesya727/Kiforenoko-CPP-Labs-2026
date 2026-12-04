#include "lab4.h"

#include <algorithm>
#include <iomanip>
#include <random>
#include <string>

namespace {
const std::size_t STATIC_SIZE = 7;
const int RANDOM_MIN = 0;
const int RANDOM_MAX = 99;
const std::size_t TABLE_WIDTH = 18;
const std::size_t COLUMN_WIDTH = 14;
const std::size_t LINE_WIDTH = 46;

int randInt() {
    static std::default_random_engine gen(std::random_device{}());
    static std::uniform_int_distribution<int> dist(RANDOM_MIN, RANDOM_MAX);
    return dist(gen);
}

void print(const int* a, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << a[i] << (i + 1 < n ? ", " : "\n");
    }
}

void selSort(int* a, std::size_t n, bool asc, std::size_t& comparisons, std::size_t& swaps) {
    comparisons = 0;
    swaps = 0;
    for (std::size_t i = 0; i < n - 1; ++i) {
        std::size_t k = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            ++comparisons;
            if (asc ? a[j] < a[k] : a[j] > a[k]) {
                k = j;
            }
        }
        if (k != i) {
            std::swap(a[i], a[k]);
            ++swaps;
        }
    }
}

void bubSort(int* a, std::size_t n, bool asc, std::size_t& comparisons, std::size_t& swaps) {
    comparisons = 0;
    swaps = 0;
    for (std::size_t i = 0; i < n - 1; ++i) {
        bool wasSwap = false;
        for (std::size_t j = 0; j < n - 1 - i; ++j) {
            ++comparisons;
            if (asc ? a[j] > a[j + 1] : a[j] < a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                ++swaps;
                wasSwap = true;
            }
        }
        if (!wasSwap) {
            break;
        }
    }
}

void table(const std::string& label, std::size_t selComp, std::size_t selSwap, std::size_t bubComp, std::size_t bubSwap) {
    // Отступы в заголовке заданы вручную: std::setw считает байты, а кириллица в UTF-8 занимает по два байта.
    std::cout << label << "\n"
              << std::left << "Метод             Сравнений     Перестановок\n"
              << std::string(LINE_WIDTH, '-') << "\n"
              << std::setw(TABLE_WIDTH) << "Selection Sort" << std::setw(COLUMN_WIDTH) << selComp << std::setw(COLUMN_WIDTH) << selSwap << "\n"
              << std::setw(TABLE_WIDTH) << "Bubble Sort" << std::setw(COLUMN_WIDTH) << bubComp << std::setw(COLUMN_WIDTH) << bubSwap << "\n\n";
}

void run(int* arr, std::size_t n, const std::string& prefix) {
    int* a = new int[n];
    int* b = new int[n];
    std::size_t selComp = 0;
    std::size_t selSwap = 0;
    std::size_t bubComp = 0;
    std::size_t bubSwap = 0;

    std::cout << "Исходный: ";
    print(arr, n);

    std::copy_n(arr, n, a);
    std::copy_n(arr, n, b);
    selSort(a, n, true, selComp, selSwap);
    bubSort(b, n, true, bubComp, bubSwap);
    std::cout << "По возрастанию: ";
    print(a, n);
    table(prefix + " — по возрастанию (исходный)", selComp, selSwap, bubComp, bubSwap);

    selSort(a, n, true, selComp, selSwap);
    bubSort(b, n, true, bubComp, bubSwap);
    std::cout << "Повторно: ";
    print(a, n);
    table(prefix + " — по возрастанию (повторно)", selComp, selSwap, bubComp, bubSwap);

    selSort(a, n, false, selComp, selSwap);
    bubSort(b, n, false, bubComp, bubSwap);
    std::cout << "По убыванию: ";
    print(a, n);
    table(prefix + " — по убыванию", selComp, selSwap, bubComp, bubSwap);

    delete[] a;
    delete[] b;
}

}  // namespace

namespace lab4 {

[[nodiscard]] Task showMenu() {
    std::cout << "\n=== Меню ===\n1. Статический\n2. Динамический\n0. Выход\nВыбор: ";
    int choice = 0;
    std::cin >> choice;
    return static_cast<Task>(choice);
}

void runApplication() {
    bool r = true;
    while (r) {
        switch (showMenu()) {
            case Task::StaticArray:
                taskStaticArray();
                break;
            case Task::DynamicArray:
                taskDynamicArray();
                break;
            case Task::Exit:
                r = false;
                std::cout << "Выход.\n";
                break;
            default:
                std::cout << "Неверный выбор.\n";
                break;
        }
    }
}

void taskStaticArray() {
    std::cout << "\n--- Статический (" << STATIC_SIZE << ") ---\n";
    int arr[STATIC_SIZE];
    for (int& value : arr) {
        value = randInt();
    }
    run(arr, STATIC_SIZE, "Статический");
}

void taskDynamicArray() {
    std::cout << "\n--- Динамический ---\nРазмер: ";
    std::size_t n = 0;
    std::cin >> n;
    if (n == 0) {
        std::cout << "Размер > 0\n";
        return;
    }

    int* arr = new int[n];
    for (std::size_t i = 0; i < n; ++i) {
        arr[i] = randInt();
    }

    std::cout << "Исходный: ";
    print(arr, n);
    std::cout << "1 — по возрастанию, 2 — по убыванию: ";
    int order = 0;
    std::cin >> order;
    const bool asc = (order == 1);

    int* a = new int[n];
    int* b = new int[n];
    std::size_t selComp = 0;
    std::size_t selSwap = 0;
    std::size_t bubComp = 0;
    std::size_t bubSwap = 0;
    std::copy_n(arr, n, a);
    std::copy_n(arr, n, b);
    selSort(a, n, asc, selComp, selSwap);
    bubSort(b, n, asc, bubComp, bubSwap);

    std::cout << "Отсортированный: ";
    print(a, n);
    table("Динамический", selComp, selSwap, bubComp, bubSwap);

    delete[] arr;
    delete[] a;
    delete[] b;
}

}  // namespace lab4
