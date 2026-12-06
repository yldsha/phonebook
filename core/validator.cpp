#include "validator.h"

#include <codecvt>
#include <locale>
#include <regex>
#include <stdexcept>


std::string Validator::trim(const std::string &text) {
    const char *spaces = " \t\r\n";
    auto first = text.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return "";
    }
    auto last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}


bool Validator::checkName(std::string &name) {
    name = trim(name);

    if (name.empty() || name.back() == '-') {
        return false;
    }

    static const std::wregex pattern(
        L"[A-Za-z\u0410-\u044F\u0401\u0451]"
        L"[A-Za-z\u0410-\u044F\u0401\u0451 0-9-]*"
    );

    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    try {
        std::wstring letters = converter.from_bytes(name);
        return std::regex_match(letters, pattern);
    } catch (const std::range_error &) {
        return false;   // строка не является корректным UTF-8
    }
}


bool Validator::checkPhone(std::string &number) {
    number = trim(number);

    static const std::regex pattern(
        R"((\+7|8)([0-9]{10}|\([0-9]{3}\)([0-9]{7}|[0-9]{3}-[0-9]{2}-[0-9]{2})))"
    );

    return std::regex_match(number, pattern);
}

bool Validator::checkEmail(std::string &email) {
    std::string cleaned;
    for (char ch : email) {
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            cleaned += ch;
        }
    }
    email = cleaned;

    static const std::regex pattern(R"([A-Za-z0-9]+@[A-Za-z0-9]+(\.[A-Za-z0-9]+)*)");
    return std::regex_match(email, pattern);
}

// Дата рождения необязательна: пустая допустима.

bool Validator::checkBirthDate(const Date &date) {
    if (date.isEmpty()) {
        return true;
    }
    return date.isValid() && date.isBefore(Date::today());
}


bool Validator::checkContact(Contact &contact, std::string &error) {
    if (!checkName(contact.lastName)) {
        error = "Фамилия обязательна: буквы, цифры, пробел и дефис, начинается с буквы, не заканчивается дефисом";
        return false;
    }
    if (!checkName(contact.firstName)) {
        error = "Имя обязательно: буквы, цифры, пробел и дефис, начинается с буквы, не заканчивается дефисом";
        return false;
    }

    // Отчество необязательно: если пустое, не проверяем.
    contact.middleName = trim(contact.middleName);
    if (!contact.middleName.empty() && !checkName(contact.middleName)) {
        error = "Отчество: буквы, цифры, пробел и дефис, начинается с буквы, не заканчивается дефисом";
        return false;
    }


    contact.address = trim(contact.address);

    if (!checkEmail(contact.email)) {
        error = "Email обязателен, формат: имя@домен (латинские буквы и цифры)";
        return false;
    }

    if (!checkBirthDate(contact.birthDate)) {
        error = "Дата рождения должна существовать и быть раньше сегодняшней";
        return false;
    }

    if (contact.phones.empty()) {
        error = "Нужен хотя бы один номер телефона";
        return false;
    }
    for (PhoneNumber &phone : contact.phones) {
        if (!checkPhone(phone.number)) {
            error = "Неверный формат телефона: " + phone.number;
            return false;
        }
    }

    error.clear();
    return true;
}