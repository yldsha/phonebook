#pragma once

#include <string>
#include "phonebook.h"


class ConsoleUI {
public:
    explicit ConsoleUI(PhoneBook &book);
    void run();                                   // главный цикл: показать меню, выполнить выбор, повторить

private:
    void showMenu() const;
    void listContacts() const;
    void addContact();
    void editContact();
    void removeContact();
    void searchContacts() const;
    void sortContacts();

    Contact readContact(const Contact &initial);  
    void printContact(const Contact &contact) const;
    std::string ask(const std::string &prompt);   // вывести вопрос и прочитать строку

    PhoneBook &m_book;
};