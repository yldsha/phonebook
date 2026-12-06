#include "contact.h"

std::string Contact::fullName() const {
    std::string result = lastName + " " + firstName;

    if (!middleName.empty()) {
        result += " " + middleName;
    }

    return result;
}