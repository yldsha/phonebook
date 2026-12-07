#include "consoleui.h"
#include "validator.h"
#include <iostream>

ConsoleUI::ConsoleUI(PhoneBook &book)
    : m_book(book) {
}

void ConsoleUI::showMenu() const {
    std::cout << "\nТелефонный справочник\n"
              << "1. Показать контакты\n"
              << "2. Добавить контакт\n"
              << "0. Выйти\n";
}

std::string ConsoleUI::ask(const std::string &prompt) {
    std::cout << prompt;
    std::string answer;
    std::getline(std::cin, answer);
    return answer;
}

void ConsoleUI::printContact(const Contact &contact) const {
    std::cout << '\n' << contact.id << ". " << contact.fullName() << '\n';
    std::cout << "Email: " << contact.email << '\n';

    if (!contact.address.empty()) {
        std::cout << "Адрес: " << contact.address << '\n';
    }

    if (!contact.birthDate.isEmpty()) {
        std::cout << "Дата рождения: " << contact.birthDate.toString() << '\n';
    }

    for (const PhoneNumber &phone : contact.phones) {
        switch (phone.type) {
        case PhoneType::Work:
            std::cout << "Рабочий: ";
            break;
        case PhoneType::Home:
            std::cout << "Домашний: ";
            break;
        case PhoneType::Office:
            std::cout << "Служебный: ";
            break;
        }

        std::cout << phone.number << '\n';
    }
}

void ConsoleUI::listContacts() const {
    if (m_book.contacts().empty()) {
        std::cout << "Справочник пуст.\n";
        return;
    }

    for (const Contact &contact : m_book.contacts()) {
        printContact(contact);
    }
}

void ConsoleUI::addContact() {
    Contact contact;
    contact.lastName = ask("Фамилия: ");
    contact.firstName = ask("Имя: ");
    contact.middleName = ask("Отчество (Enter — пропустить): ");
    contact.address = ask("Адрес (Enter — пропустить): ");
    contact.email = ask("Email: ");

    while (true) {
        std::string text = ask("Дата рождения ДД.ММ.ГГГГ (Enter — пропустить): ");
        if (!std::cin) {
            return;
        }

        if (text.empty()) {
            break;
        }

        Date date;
        if (Date::parse(text, date) && date.isValid() && date.isBefore(Date::today())) {
            contact.birthDate = date;
            break;
        }

        std::cout << "Введи существующую дату раньше сегодняшней.\n";
    }

    while (true) {
        std::cout << "\nТип телефона:\n"
                  << "1. Рабочий\n"
                  << "2. Домашний\n"
                  << "3. Служебный\n"
                  << "0. Закончить ввод телефонов\n";

        std::string choice = ask("Выбери действие: ");
        if (!std::cin) {
            return;
        }

        if (choice == "0") {
            if (contact.phones.empty()) {
                std::cout << "Нужен хотя бы один номер.\n";
                continue;
            }
            break;
        }

        PhoneNumber phone;

        if (choice == "1") {
            phone.type = PhoneType::Work;
        } else if (choice == "2") {
            phone.type = PhoneType::Home;
        } else if (choice == "3") {
            phone.type = PhoneType::Office;
        } else {
            std::cout << "Введи 0, 1, 2 или 3.\n";
            continue;
        }

        phone.number = ask("Номер телефона: ");
        if (!std::cin) {
            return;
        }

        if (!Validator::checkPhone(phone.number)) {
            std::cout << "Неверный формат. Пример: +7(812)123-45-67\n";
            continue;
        }

        contact.phones.push_back(phone);
    }

    std::string error;
    if (!m_book.addContact(contact, error)) {
        std::cout << error << '\n';
        return;
    }

    std::cout << "Контакт добавлен. ID: " << contact.id << '\n';
}

void ConsoleUI::run() {
    while (true) {
        showMenu();
        std::string choice = ask("Выбери действие: ");

        if (!std::cin || choice == "0") {
            return;
        }

        if (choice == "1") {
            listContacts();
        } else if (choice == "2") {
            addContact();
        } else {
            std::cout << "Введи 0, 1 или 2.\n";
        }
    }
}