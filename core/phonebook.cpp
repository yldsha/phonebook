#include "phonebook.h"
#include "validator.h"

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

const Contact *PhoneBook::findById(int id) const {
    for (const Contact &contact : m_contacts) {
        if (contact.id == id) {
            return &contact;
        }
    }
    return nullptr;
}

bool PhoneBook::addContact(Contact &contact, std::string &error) {
    if (!Validator::checkContact(contact, error)) {
        return false;
    }
    if (m_storage == nullptr) {
        error = "Хранилище не задано";
        return false;
    }
    if (!m_storage->add(contact)) {
        error = "Не удалось сохранить контакт";
        return false;
    }
    m_contacts.push_back(contact);
    return true;
}
bool PhoneBook::updateContact(Contact &contact, std::string &error) {
    if (!Validator::checkContact(contact, error)) {
        return false;
    }

    if (m_storage == nullptr) {
        error = "Хранилище не задано";
        return false;
    }

    for (Contact &saved : m_contacts) {
        if (saved.id == contact.id) {
            if (!m_storage->update(contact)) {
                error = "Не удалось сохранить изменения";
                return false;
            }

            saved = contact;
            return true;
        }
    }

    error = "Контакт с таким id не найден";
    return false;
}

bool PhoneBook::removeContact(int id) {
    if (m_storage == nullptr) {
        return false;
    }
    for (auto it = m_contacts.begin(); it != m_contacts.end(); ++it) {
        const Contact &saved = *it;
        if (saved.id == id) {
            bool removed = m_storage->remove(id);
            if (removed == false) {
                return false;
            }
            m_contacts.erase(it);
            return true;
        }
    }

    return false;
}