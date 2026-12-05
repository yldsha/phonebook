#pragma once

#include <string>
#include <vector>
#include "date.h"

enum class PhoneType { Work, Home, Office };

struct PhoneNumber {
    std::string number;
    PhoneType type = PhoneType::Work;
};


struct Contact {
    int id = 0;                       // уникальный номер; 0 — ещё не сохранён

    std::string lastName;            
    std::string firstName;       
    std::string middleName;           
    std::string address;
    Date birthDate;                   // пустая, если не указана
    std::string email;            
    std::vector<PhoneNumber> phones;  //  минимум один

    std::string fullName() const;     // "Фамилия Имя Отчество"
};