#include <clocale>

#include "lab4.h"

int main() {
    std::setlocale(LC_ALL, "Russian");
    lab4::runApplication();
    return 0;
}
