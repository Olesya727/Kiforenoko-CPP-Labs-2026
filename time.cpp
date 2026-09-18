#include <iostream>
#include <limits>

// Константы вместо магических чисел
namespace {
    const int MIN_HOUR = 0;
    const int MAX_HOUR = 23;
    const int MIN_MINUTE = 0;
    const int MAX_MINUTE = 59;
    const int MORNING_START = 5;
    const int DAY_START = 12;
    const int EVENING_START = 18;
    const int NIGHT_END = 24;
}

// Функция проверки корректности времени
bool isValidTime(int hours, int minutes) {
    if (hours < MIN_HOUR || hours > MAX_HOUR) {
        return false;
    }
    if (minutes < MIN_MINUTE || minutes > MAX_MINUTE) {
        return false;
    }
    return true;
}

// Функция определения времени суток
const char* getPartOfDay(int hours) {
    if (hours >= MORNING_START && hours < DAY_START) {
        return "утра";
    } else if (hours > DAY_START && hours < EVENING_START) {
        return "дня";
    } else if (hours >= EVENING_START || hours == DAY_START) {
        if (hours == DAY_START) {
            return ""; // особое случае - полдень
        }
        return "вечера";
    } else {
        return "ночи";
    }
}

// Функция получения правильного окончания для часов
const char* getHourEnding(int hours) {
    if (hours == 1 || hours == 13) {
        return "час";
    } else if ((hours >= 2 && hours <= 4) || (hours >= 14 && hours <= 16)) {
        return "часа";
    } else {
        return "часов";
    }
}

// Функция получения правильного окончания для минут
const char* getMinuteEnding(int minutes) {
    int lastDigit = minutes % 10;
    int lastTwoDigits = minutes % 100;
    
    if (lastTwoDigits >= 11 && lastTwoDigits <= 14) {
        return "минут";
    } else if (lastDigit == 1) {
        return "минута";
    } else if (lastDigit >= 2 && lastDigit <= 4) {
        return "минуты";
    } else {
        return "минут";
    }
}

// Преобразование 24-часового формата в 12-часовой
int convertTo12HourFormat(int hours) {
    if (hours == 0 || hours == 12) {
        return 12;
    } else if (hours > 12) {
        return hours - 12;
    } else {
        return hours;
    }
}

int main() {
    int hours, minutes;
    
    // Ввод данных
    std::cout << "Введите часы и минуты (например: 14 30): ";
    std::cin >> hours >> minutes;
    
    // Проверка на ошибки ввода
    if (std::cin.fail()) {
        std::cout << "Ошибка: введены недопустимые данные" << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 1;
    }
    
    // Проверка корректности времени
    if (!isValidTime(hours, minutes)) {
        std::cout << hours << " " << minutes << " - введены недопустимые данные" << std::endl;
        return 1;
    }
    
    // Особые случаи
    if (hours == 12 && minutes == 0) {
        std::cout << "12 00 - полдень" << std::endl;
        return 0;
    }
    
    if (hours == 0 && minutes == 0) {
        std::cout << "00 00 - полночь" << std::endl;
        return 0;
    }
    
    // Получаем время суток
    const char* partOfDay = getPartOfDay(hours);
    
    // Преобразуем часы в 12-часовой формат
    int displayHours = convertTo12HourFormat(hours);
    
    // Получаем окончания
    const char* hourEnding = getHourEnding(displayHours);
    const char* minuteEnding = getMinuteEnding(minutes);
    
    // Вывод результата
    if (minutes == 0) {
        // Точный час
        if (hours >= MORNING_START && hours < DAY_START) {
            std::cout << hours << " 00 - " << displayHours << " " << hourEnding 
                      << " " << partOfDay << " ровно" << std::endl;
        } else if (hours > DAY_START && hours < EVENING_START) {
            std::cout << hours << " 00 - " << displayHours << " " << hourEnding 
                      << " " << partOfDay << " ровно" << std::endl;
        } else if (hours >= EVENING_START) {
            std::cout << hours << " 00 - " << displayHours << " " << hourEnding 
                      << " вечера ровно" << std::endl;
        } else {
            std::cout << hours << " 00 - " << displayHours << " " << hourEnding 
                      << " ночи ровно" << std::endl;
        }
    }
else {
        // Часы и минуты
        std::cout << hours << " " << minutes << " - " << displayHours << " " 
                  << hourEnding << " " << minutes << " " << minuteEnding << " " 
                  << partOfDay << ";" << std::endl;
}
    
    return 0;
}