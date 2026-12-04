#pragma once
#include <cstddef>
#include <iostream>

namespace lab4 {

enum class Task {
    StaticArray = 1,
    DynamicArray = 2,
    Exit = 0
};

[[nodiscard]] Task showMenu();
void runApplication();
void taskStaticArray();
void taskDynamicArray();

}  // namespace lab4
