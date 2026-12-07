#include "consoleui.h"

#include <iostream>

ConsoleUI::ConsoleUI(PhoneBook &book)
    : m_book(book) {
}

void ConsoleUI::showMenu() const {
    std::cout << "\nТелефонный справочник\n"
              << "1. Показать контакты\n"
              << "0. Выйти\n";
}

void ConsoleUI::listContacts() const {
    if (m_book.contacts().empty()) {
        std::cout << "Справочник пуст.\n";
        return;
    }

    for (const Contact &contact : m_book.contacts()) {
        std::cout << contact.id << ". " << contact.fullName() << '\n';
    }
}

void ConsoleUI::run() {
    std::string choice;

    while (true) {
        showMenu();
        std::cout << "Выбери действие: ";

        if (!std::getline(std::cin, choice)) {
            return;
        }

        if (choice == "0") {
            return;
        } else if (choice == "1") {
            listContacts();
        } else {
            std::cout << "Введи 1 или 0.\n";
        }
    }
}