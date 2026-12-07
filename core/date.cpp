#include "date.h"

#include <ctime>
#include <iomanip>
#include <sstream>

bool Date::isEmpty() const {
    return day == 0 && month == 0 && year == 0;
}

bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int Date::daysInMonth(int month, int year) {
    switch (month) {
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        return isLeapYear(year) ? 29 : 28;
    default:
        return 31;
    }
}

bool Date::isValid() const {
    if (year < 1 || month < 1 || month > 12) return false;
    return day >= 1 && day <= daysInMonth(month, year);
}

bool Date::isBefore(const Date &other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

std::string Date::toString() const {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << day << '.'
        << std::setw(2) << month << '.'
        << std::setw(4) << year;
    return out.str();
}

Date Date::today() {
    std::time_t now = std::time(nullptr);
    std::tm *local = std::localtime(&now);
    Date d;
    d.day = local->tm_mday;
    d.month = local->tm_mon + 1;
    d.year = local->tm_year + 1900;
    return d;
}

bool Date::parse(const std::string &text, Date &result) {
    std::istringstream in(text);
    Date d;
    char dot1 = 0, dot2 = 0;
    if (!(in >> d.day >> dot1 >> d.month >> dot2 >> d.year)) return false;
    if (dot1 != '.' || dot2 != '.') return false;
    in >> std::ws;
    if (!in.eof()) return false;
    result = d;
    return true;
}