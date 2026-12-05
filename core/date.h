#pragma once

#include <string>

struct Date {
    int day = 0;
    int month = 0;
    int year = 0;

    bool isEmpty() const;                     // дата не задана (все поля 0)
    bool isValid() const;                     // существует ли такая дата
    bool isBefore(const Date &other) const;   // раньше ли, чем other
    std::string toString() const;             // в виде "дд.мм.гггг"

    static bool isLeapYear(int year);         // високосный ли год
    static int daysInMonth(int month, int year);
    static Date today();                      // сегодняшняя дата из системы
    static bool parse(const std::string &text, Date &result);  // разобрать "дд.мм.гггг"
};