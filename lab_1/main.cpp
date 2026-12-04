#include <iostream>
#include <limits>

namespace {
const int MIN_HOUR = 0;
const int MAX_HOUR = 23;
const int MIN_MINUTE = 0;
const int MAX_MINUTE = 59;
const int MORNING_START = 5;
const int DAY_START = 12;
const int EVENING_START = 18;
const int HOURS_IN_HALF_DAY = 12;
const int HOURS_WITH_HOUR_ENDING = 1;
const int HOURS_WITH_HOURS_ENDING_FROM = 2;
const int HOURS_WITH_HOURS_ENDING_TO = 4;
const int SECOND_HOURS_WITH_HOURS_ENDING_FROM = 14;
const int SECOND_HOURS_WITH_HOURS_ENDING_TO = 16;
const int MINUTES_TEENS_FROM = 11;
const int MINUTES_TEENS_TO = 14;
const int LAST_DIGIT_WITH_MINUTE_ENDING = 1;
const int LAST_DIGIT_WITH_MINUTES_ENDING_FROM = 2;
const int LAST_DIGIT_WITH_MINUTES_ENDING_TO = 4;
const int DECIMAL_BASE = 10;
const int HUNDRED = 100;
}  // namespace

bool isValidTime(int hours, int minutes) {
    if (hours < MIN_HOUR || hours > MAX_HOUR) {
        return false;
    }
    if (minutes < MIN_MINUTE || minutes > MAX_MINUTE) {
        return false;
    }
    return true;
}

const char* getPartOfDay(int hours) {
    if (hours >= MORNING_START && hours < DAY_START) {
        return "утра";
    }
    if (hours >= DAY_START && hours < EVENING_START) {
        return "дня";
    }
    if (hours >= EVENING_START) {
        return "вечера";
    }
    return "ночи";
}

const char* getHourEnding(int hours) {
    if (hours == HOURS_WITH_HOUR_ENDING || hours == HOURS_WITH_HOUR_ENDING + HOURS_IN_HALF_DAY) {
        return "час";
    }
    if ((hours >= HOURS_WITH_HOURS_ENDING_FROM && hours <= HOURS_WITH_HOURS_ENDING_TO) ||
        (hours >= SECOND_HOURS_WITH_HOURS_ENDING_FROM && hours <= SECOND_HOURS_WITH_HOURS_ENDING_TO)) {
        return "часа";
    }
    return "часов";
}

const char* getMinuteEnding(int minutes) {
    const int lastDigit = minutes % DECIMAL_BASE;
    const int lastTwoDigits = minutes % HUNDRED;

    if (lastTwoDigits >= MINUTES_TEENS_FROM && lastTwoDigits <= MINUTES_TEENS_TO) {
        return "минут";
    }
    if (lastDigit == LAST_DIGIT_WITH_MINUTE_ENDING) {
        return "минута";
    }
    if (lastDigit >= LAST_DIGIT_WITH_MINUTES_ENDING_FROM && lastDigit <= LAST_DIGIT_WITH_MINUTES_ENDING_TO) {
        return "минуты";
    }
    return "минут";
}

int convertTo12HourFormat(int hours) {
    if (hours == MIN_HOUR || hours == HOURS_IN_HALF_DAY) {
        return HOURS_IN_HALF_DAY;
    }
    if (hours > HOURS_IN_HALF_DAY) {
        return hours - HOURS_IN_HALF_DAY;
    }
    return hours;
}

int main() {
    int hours = 0;
    int minutes = 0;

    std::cout << "Введите часы и минуты (например: 14 30): ";
    std::cin >> hours >> minutes;

    if (std::cin.fail()) {
        std::cout << "Ошибка: введены недопустимые данные" << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return 1;
    }

    if (!isValidTime(hours, minutes)) {
        std::cout << hours << " " << minutes << " - введены недопустимые данные" << std::endl;
        return 1;
    }

    if (hours == HOURS_IN_HALF_DAY && minutes == MIN_MINUTE) {
        std::cout << "12 00 - полдень" << std::endl;
        return 0;
    }

    if (hours == MIN_HOUR && minutes == MIN_MINUTE) {
        std::cout << "00 00 - полночь" << std::endl;
        return 0;
    }

    const char* partOfDay = getPartOfDay(hours);
    const int displayHours = convertTo12HourFormat(hours);
    const char* hourEnding = getHourEnding(displayHours);
    const char* minuteEnding = getMinuteEnding(minutes);

    if (minutes == MIN_MINUTE) {
        std::cout << hours << " 00 - " << displayHours << " " << hourEnding << " " << partOfDay << " ровно" << std::endl;
    } else {
        std::cout << hours << " " << minutes << " - " << displayHours << " " << hourEnding << " " << minutes << " " << minuteEnding << " "
                  << partOfDay << ";" << std::endl;
    }

    return 0;
}
