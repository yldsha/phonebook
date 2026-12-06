#include "phonebook.h"

PhoneBook::PhoneBook(ContactStorage *storage)
    : m_storage(storage) {
}

bool PhoneBook::load() {
    if (m_storage == nullptr) {
        return false;
    }

    if (!m_storage->open()) {
        return false;
    }

    m_contacts = m_storage->loadAll();
    return true;
}

const std::vector<Contact> &PhoneBook::contacts() const {
    return m_contacts;
}