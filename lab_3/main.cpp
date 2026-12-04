#include <clocale>

#include "lab3.h"

int main() {
    std::setlocale(LC_ALL, "Russian");
    lab3::runApplication();
    return 0;
}
