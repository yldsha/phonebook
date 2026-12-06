#include <iostream>
#include "validator.h"

void testPhone(std::string s) {
    bool ok = Validator::checkPhone(s);
    std::cout << "телефон [" << s << "] -> " << (ok ? "OK" : "нет") << "\n";
}
void testName(std::string s) {
    bool ok = Validator::checkName(s);
    std::cout << "имя     [" << s << "] -> " << (ok ? "OK" : "нет") << "\n";
}
void testEmail(std::string s) {
    bool ok = Validator::checkEmail(s);
    std::cout << "email   [" << s << "] -> " << (ok ? "OK" : "нет") << "\n";
}

int main() {
    // все шесть должны быть OK
    testPhone("+78121234567");   testPhone("88121234567");
    testPhone("+7(812)1234567"); testPhone("8(812)1234567");
    testPhone("+7(812)123-45-67"); testPhone("8(812)123-45-67");
    // все должны быть "нет"
    testPhone("+7 812 1234567"); testPhone("7812123456"); testPhone("+7(812)123-4567");

    std::cout << "\n";
    testName("  Иван  ");        // OK, внутри скобок останется Иван
    testName("Анна-Мария");      // OK
    testName("Иван2");           // OK
    testName("-Иван");           // нет
    testName("Иван-");           // нет
    testName("2Иван");           // нет
    testName("Иван_");           // нет

    std::cout << "\n";
    testEmail(" ivan @ mail.ru ");   // OK, станет ivan@mail.ru
    testEmail("ivan@");              // нет
    testEmail("@mail.ru");           // нет
    testEmail("иван@mail.ru");       // нет
    return 0;
}