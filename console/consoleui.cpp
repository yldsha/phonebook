#include "consoleui.h"
#include "validator.h"
#include <iostream>
#include <sstream>

ConsoleUI::ConsoleUI(PhoneBook &book)
    : m_book(book) {
}

void ConsoleUI::showMenu() const {
    std::cout << "\nТелефонный справочник\n"
              << "1. Показать контакты\n"
              << "2. Добавить контакт\n"
              << "3. Редактировать контакт\n"
              << "4. Удалить контакт\n"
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

Contact ConsoleUI::readContact(const Contact &initial) {
    Contact contact = initial;
    bool adding = (contact.id == 0);
    std::string field;

    if (!adding) {
        std::cout << "1. Фамилия\n2. Имя\n3. Отчество\n4. Адрес\n"
                  << "5. Email\n6. Дата рождения\n7. Заменить список телефонов\n";
        do {
            field = ask("Какое поле изменить (1–7)? ");
            if (!std::cin) {
                return contact;
            }
        } while (field.size() != 1 || field[0] < '1' || field[0] > '7');
    }

    if (adding || field == "1") {
        contact.lastName = ask("Фамилия: ");
    }
    if (adding || field == "2") {
        contact.firstName = ask("Имя: ");
    }
    if (adding || field == "3") {
        contact.middleName = ask("Отчество (Enter — пропустить): ");
    }
    if (adding || field == "4") {
        contact.address = ask("Адрес (Enter — пропустить): ");
    }
    if (adding || field == "5") {
        contact.email = ask("Email: ");
    }

    if (adding || field == "6") {
        while (true) {
            std::string text = ask("Дата рождения ДД.ММ.ГГГГ (Enter — пропустить): ");
            if (!std::cin) {
                return contact;
            }

            if (text.empty()) {
                contact.birthDate = Date{};
                break;
            }

            Date date;
            if (Date::parse(text, date) && date.isValid() && date.isBefore(Date::today())) {
                contact.birthDate = date;
                break;
            }

            std::cout << "Введи существующую дату раньше сегодняшней.\n";
        }
    }

    if (adding || field == "7") {
        contact.phones.clear();
        while (true) {
            std::cout << "\nТип телефона:\n"
                      << "1. Рабочий\n"
                      << "2. Домашний\n"
                      << "3. Служебный\n"
                      << "0. Закончить ввод телефонов\n";

            std::string choice = ask("Выбери действие: ");
            if (!std::cin) {
                return contact;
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
                return contact;
            }

            if (!Validator::checkPhone(phone.number)) {
                std::cout << "Неверный формат. Пример: +7(812)123-45-67\n";
                continue;
            }

            contact.phones.push_back(phone);
        }
    }

    return contact;
}

void ConsoleUI::addContact() {
    Contact contact = readContact(Contact{});
    if (!std::cin) {
        return;
    }

    std::string error;
    if (!m_book.addContact(contact, error)) {
        std::cout << error << '\n';
        return;
    }

    std::cout << "Контакт добавлен. ID: " << contact.id << '\n';
}

void ConsoleUI::editContact() {
    std::istringstream input(ask("ID контакта: "));
    int id;
    char extra;
    if (!(input >> id) || id <= 0 || (input >> extra)) {
        std::cout << "Введи целый положительный ID.\n";
        return;
    }

    const Contact *found = m_book.findById(id);
    if (found == nullptr) {
        std::cout << "Контакт не найден.\n";
        return;
    }

    printContact(*found);
    Contact edited = readContact(*found);
    if (!std::cin) {
        return;
    }

    std::string error;
    if (!m_book.updateContact(edited, error)) {
        std::cout << error << '\n';
        return;
    }

    std::cout << "Изменения сохранены.\n";
}

void ConsoleUI::removeContact() {
    std::istringstream input(ask("ID контакта: "));
    int id;
    char extra;
    if (!(input >> id) || id <= 0 || (input >> extra)) {
        std::cout << "Введи целый положительный ID.\n";
        return;
    }

    const Contact *found = m_book.findById(id);
    if (found == nullptr) {
        std::cout << "Контакт не найден.\n";
        return;
    }

    printContact(*found);
    if (ask("Удалить этот контакт? (да/нет): ") != "да") {
        std::cout << "Удаление отменено.\n";
        return;
    }

    if (m_book.removeContact(id)) {
        std::cout << "Контакт удалён.\n";
    } else {
        std::cout << "Не удалось удалить контакт.\n";
    }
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
        } else if (choice == "3") {
            editContact();
        } else if (choice == "4") {
            removeContact();
        } else {
            std::cout << "Введи 0, 1, 2, 3 или 4.\n";
        }
    }
}
