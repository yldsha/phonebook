#include "phonebook.h"
#include "validator.h"
#include <codecvt>
#include <locale>
#include <algorithm>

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

static std::wstring toLower(const std::string &text) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
    std::wstring letters = converter.from_bytes(text);
    const std::wstring upper = L"ABCDEFGHIJKLMNOPQRSTUVWXYZАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const std::wstring lower = L"abcdefghijklmnopqrstuvwxyzабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    for (wchar_t &letter : letters) {
        auto pos = upper.find(letter);
        if (pos != std::wstring::npos) {
            letter = lower[pos];
        }
    }
    return letters;
}

static bool matchesText(const std::string &text, const std::string &query) {
    if (query.empty()) {
        return true;
    }
    std::wstring field = toLower(text);
    std::wstring part = toLower(query);
    return field.find(part) != std::wstring::npos;
}

static bool matchesPhone(const Contact &contact, const std::string &query) {
    if (query.empty()) {
        return true;
    }

    for (const PhoneNumber &phone : contact.phones) {
        if (phone.number.find(query) != std::string::npos) {
            return true;
        }
    }

    return false;
}

std::vector<Contact> PhoneBook::search(const SearchQuery &query) const {
    std::vector<Contact> result;
    for (const Contact &contact : m_contacts) {
        if (matchesText(contact.lastName, query.lastName) &&
            matchesText(contact.firstName, query.firstName) &&
            matchesText(contact.email, query.email) &&
            matchesPhone(contact, query.phone)) {
            result.push_back(contact);
        }
    }
    return result;
}

void PhoneBook::sortBy(ContactField field, bool ascending) {
    std::stable_sort(m_contacts.begin(), m_contacts.end(),
        [field, ascending](const Contact &left, const Contact &right) {
            if (field == ContactField::BirthDate) {
                if (left.birthDate.isEmpty()) {
                    return false;
                }
                if (right.birthDate.isEmpty()) {
                    return true;
                }

                if (ascending) {
                    return left.birthDate.isBefore(right.birthDate);
                }
                return right.birthDate.isBefore(left.birthDate);
            }

            if (field == ContactField::Phone) {
                if (left.phones.empty()) {
                    return false;
                }
                if (right.phones.empty()) {
                    return true;
                }

                const std::string &a = left.phones.front().number;
                const std::string &b = right.phones.front().number;

                if (ascending) {
                    return a < b;
                }
                return a > b;
            }

            std::wstring a;
            std::wstring b;

            if (field == ContactField::FirstName) {
                a = toLower(left.firstName);
                b = toLower(right.firstName);
            } else if (field == ContactField::MiddleName) {
                a = toLower(left.middleName);
                b = toLower(right.middleName);
            } else if (field == ContactField::Address) {
                a = toLower(left.address);
                b = toLower(right.address);
            } else if (field == ContactField::Email) {
                a = toLower(left.email);
                b = toLower(right.email);
            } else {
                a = toLower(left.lastName);
                b = toLower(right.lastName);
            }

            if (ascending) {
                return a < b;
            }
            return a > b;
        });
}