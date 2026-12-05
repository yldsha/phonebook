#pragma once

#include <string>
#include <vector>
#include "contact.h"
#include "contactStorage.h"

// Поле, по которому сортируем
enum class ContactField { LastName, FirstName, MiddleName, Address, BirthDate, Email, Phone };

// Условия поиска»
struct SearchQuery {
    std::string lastName;
    std::string firstName;
    std::string email;
    std::string phone;
};


class PhoneBook {
public:
    explicit PhoneBook(ContactStorage *storage);

    bool load();                                               // открыть хранилище и прочитать контакты
    const std::vector<Contact> &contacts() const;            
    const Contact *findById(int id) const;                     // nullptr, если нет такого

    bool addContact(Contact &contact, std::string &error);     // проверить и сохранить
    bool updateContact(Contact &contact, std::string &error);  // проверить и изменить
    bool removeContact(int id);

    std::vector<Contact> search(const SearchQuery &query) const;  // поиск по нескольким полям
    void sortBy(ContactField field, bool ascending = true);

private:
    ContactStorage *m_storage;        
    std::vector<Contact> m_contacts;
};