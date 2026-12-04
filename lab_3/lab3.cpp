#include "lab3.h"

#include <cmath>
#include <iomanip>

namespace {
const int N_MAX = 100000;
const double DEFAULT_K = 1.0;
const double DEFAULT_EPSILON = 1e-6;
const double DERIVATIVE_EPSILON = 1e-15;
const double ZERO = 0.0;
const double HALF = 2.0;
const int PRINT_PRECISION = 6;

double f(double x, double k) {
    return x - k * std::cos(x);
}

double fDerivative(double x, double k) {
    return 1.0 + k * std::sin(x);
}

double phi(double x, double k) {
    return k * std::cos(x);
}

void printResult(double root, int iterations, double k) {
    std::cout << std::fixed << std::setprecision(PRINT_PRECISION);
    std::cout << "Корень: " << root << "\n";
    std::cout << "Итераций: " << iterations << "\n";
    std::cout << "f(x) = " << f(root, k) << "\n";
}

}  // namespace

namespace lab3 {

[[nodiscard]] Task showMenu() {
    std::cout << "\n=== Меню ===\n";
    std::cout << "1. Метод итераций\n";
    std::cout << "2. Метод половинного деления\n";
    std::cout << "3. Метод Ньютона\n";
    std::cout << "0. Выход\n";
    std::cout << "Выбор: ";

    int choice = 0;
    std::cin >> choice;
    return static_cast<Task>(choice);
}

void runApplication() {
    bool running = true;
    while (running) {
        const Task task = showMenu();
        switch (task) {
            case Task::Iteration:
                taskIteration();
                break;
            case Task::Bisection:
                taskBisection();
                break;
            case Task::Newton:
                taskNewton();
                break;
            case Task::Exit:
                running = false;
                std::cout << "Выход.\n";
                break;
            default:
                std::cout << "Неверный выбор.\n";
                break;
        }
    }
}

void taskIteration() {
    std::cout << "\n--- Метод итераций ---\n";
    std::cout << "Уравнение: x - k*cos(x) = 0\n";

    double k = DEFAULT_K;
    std::cout << "Коэффициент k: ";
    std::cin >> k;

    double eps = DEFAULT_EPSILON;
    std::cout << "Погрешность (1e-6, 1e-8): ";
    std::cin >> eps;

    double x = ZERO;
    std::cout << "Начальное приближение x0: ";
    std::cin >> x;

    int n = 0;
    double xNew = phi(x, k);
    while (std::fabs(xNew - x) > eps && n < N_MAX) {
        x = xNew;
        xNew = phi(x, k);
        n++;
    }

    printResult(xNew, n, k);
}

void taskBisection() {
    std::cout << "\n--- Метод половинного деления ---\n";
    std::cout << "Уравнение: x - k*cos(x) = 0\n";

    double k = DEFAULT_K;
    std::cout << "Коэффициент k: ";
    std::cin >> k;

    double eps = DEFAULT_EPSILON;
    std::cout << "Погрешность: ";
    std::cin >> eps;

    double a = ZERO;
    double b = ZERO;
    std::cout << "Левая граница a: ";
    std::cin >> a;
    std::cout << "Правая граница b: ";
    std::cin >> b;

    double fa = f(a, k);
    const double fb = f(b, k);

    if (fa * fb > ZERO) {
        std::cout << "На концах отрезка функция одного знака. Корень не найден.\n";
        return;
    }

    int n = 0;
    double mid = ZERO;
    while ((b - a) > eps && n < N_MAX) {
        mid = (a + b) / HALF;
        const double fmid = f(mid, k);
        if (fmid == ZERO) {
            break;
        }
        if (fa * fmid < ZERO) {
            b = mid;
        } else {
            a = mid;
            fa = fmid;
        }
        n++;
    }

    printResult(mid, n, k);
}

void taskNewton() {
    std::cout << "\n--- Метод Ньютона ---\n";
    std::cout << "Уравнение: x - k*cos(x) = 0\n";

    double k = DEFAULT_K;
    std::cout << "Коэффициент k: ";
    std::cin >> k;

    double eps = DEFAULT_EPSILON;
    std::cout << "Погрешность: ";
    std::cin >> eps;

    double x = ZERO;
    std::cout << "Начальное приближение x0: ";
    std::cin >> x;

    int n = 0;
    double xNew = x;
    while (n < N_MAX) {
        x = xNew;
        const double fx = f(x, k);
        const double dfx = fDerivative(x, k);
        if (std::fabs(dfx) < DERIVATIVE_EPSILON) {
            std::cout << "Производная близка к нулю.\n";
            break;
        }
        xNew = x - fx / dfx;
        n++;
        if (std::fabs(xNew - x) <= eps) {
            break;
        }
    }

    printResult(xNew, n, k);
}

}  // namespace lab3
