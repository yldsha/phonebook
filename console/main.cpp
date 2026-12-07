#include <iostream>
#include <string>

#include "validator.h"
#include "filestorage.h"
#include "phonebook.h"

void testPhone(std::string s) {
    bool ok = Validator::checkPhone(s);
    std::cout << "телефон [" << s << "] -> " << (ok ? "OK" : "нет") << '\n';
}

void testName(std::string s) {
    bool ok = Validator::checkName(s);
    std::cout << "имя     [" << s << "] -> " << (ok ? "OK" : "нет") << '\n';
}

void testEmail(std::string s) {
    bool ok = Validator::checkEmail(s);
    std::cout << "email   [" << s << "] -> " << (ok ? "OK" : "нет") << '\n';
}

int main() {
    // Допустимые форматы телефонов
    testPhone("+78121234567");
    testPhone("88121234567");
    testPhone("+7(812)1234567");
    testPhone("8(812)1234567");
    testPhone("+7(812)123-45-67");
    testPhone("8(812)123-45-67");

    // Ошибочные номера
    testPhone("+7 812 1234567");
    testPhone("7812123456");
    testPhone("+7(812)123-4567");

    std::cout << '\n';
    testName("  Иван  ");
    testName("Анна-Мария");
    testName("Иван2");
    testName("-Иван");
    testName("Иван-");
    testName("2Иван");
    testName("Иван_");

    std::cout << '\n';
    testEmail(" ivan @ mail.ru ");
    testEmail("ivan@");
    testEmail("@mail.ru");
    testEmail("иван@mail.ru");

    FileStorage storage("test_contacts.txt");
    if (!storage.open()) {
        std::cout << "Не удалось открыть файл\n";
        return 1;
    }

    Contact contact;
    contact.firstName = "Анна";
    contact.lastName = "Петрова";
    contact.address = "улица Мира, 5";
    contact.email = "anna@mail";
    contact.phones = {
        {"+78121234567", PhoneType::Work},
        {"88121234567", PhoneType::Home}
    };

    if (!storage.add(contact)) {
        std::cout << "Не удалось сохранить контакт\n";
        return 1;
    }

    contact.address = "улица Ленина, 10";
    if (!storage.update(contact)) {
        std::cout << "Не удалось изменить контакт\n";
        return 1;
    }

    FileStorage reader("test_contacts.txt");
    PhoneBook book(&reader);

    if (!book.load()) {
        std::cout << "Не удалось загрузить справочник\n";
        return 1;
    }

    std::cout << "Удаляем запись с id " << contact.id << '\n';

    if (!book.removeContact(contact.id)) {
        std::cout << "Не удалось удалить контакт\n";
        return 1;
    }

    for (const Contact &saved : book.contacts()) {
        std::cout << saved.fullName() << " | " << saved.address << '\n';

        for (const PhoneNumber &phone : saved.phones) {
            std::cout << phone.number << '\n';
        }
    }

    SearchQuery query;
    query.firstName = "АННА";
    query.phone = "812";

    std::cout << "АННА и 812: " << book.search(query).size() << '\n';

    query.phone = "999";
    std::cout << "АННА и 999: " << book.search(query).size() << '\n';

    return 0;
}