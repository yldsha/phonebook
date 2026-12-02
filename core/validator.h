#pragma once

#include <string>
#include "contact.h"

// Проверка вводимых данных по правилам из задания.

class Validator {
public:
    // Удаляет пробелы в начале и в конце строки.
    static std::string trim(const std::string &text);

    
    static bool checkName(std::string &name);      // фамилия, имя или отчество
    static bool checkPhone(std::string &phone);    // один из шести форматов
    static bool checkEmail(std::string &email);    // пробелы вокруг @ тоже убираются
    static bool checkBirthDate(const Date &date);  // существует и раньше сегодняшней

    // Проверяет контакт целиком: обязательные поля заполнены
    // (фамилия, имя, email, хотя бы один телефон) и каждое поле корректно.
    // Если что-то не так, пишет причину в error.
    static bool checkContact(Contact &contact, std::string &error);
};