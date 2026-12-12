#include "filestorage.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <limits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <filesystem>
#endif

FileStorage::FileStorage(const std::string &fileName)
    : m_fileName(fileName) {
}

bool FileStorage::open() {
    std::ofstream createFile(m_fileName, std::ios::app);
    createFile.close();
    if (!createFile) {
        return false;
    }

    std::ifstream file(m_fileName);
    if (!file) {
        return false;
    }

    std::vector<Contact> loaded;
    int maxId = 0;

    while (true) {
        file >> std::ws;
        if (file.bad()) {
            return false;
        }
        if (file.eof()) {
            break;
        }

        Contact contact;
        std::string dateText;
        int phoneCount = 0;

        if (!(file >> contact.id
                   >> std::quoted(contact.lastName)
                   >> std::quoted(contact.firstName)
                   >> std::quoted(contact.middleName)
                   >> std::quoted(contact.address)
                   >> std::quoted(dateText)
                   >> std::quoted(contact.email)
                   >> phoneCount)) {
            return false;
        }

        if (contact.id <= 0 || phoneCount < 1) {
            return false;
        }

        // Два контакта не могут иметь один и тот же id.
        for (const Contact &previous : loaded) {
            if (previous.id == contact.id) {
                return false;
            }
        }

        if (!dateText.empty()) {
            if (!Date::parse(dateText, contact.birthDate)
                || !contact.birthDate.isValid()) {
                return false;
            }
        }

        for (int i = 0; i < phoneCount; ++i) {
            std::string typeText;
            PhoneNumber phone;

            if (!(file >> typeText >> std::quoted(phone.number))) {
                return false;
            }

            if (typeText == "work") {
                phone.type = PhoneType::Work;
            } else if (typeText == "home") {
                phone.type = PhoneType::Home;
            } else if (typeText == "office") {
                phone.type = PhoneType::Office;
            } else {
                return false;
            }

            contact.phones.push_back(phone);
        }

        loaded.push_back(contact);
        if (contact.id > maxId) {
            maxId = contact.id;
        }
    }

    m_contacts.swap(loaded);
    m_nextId = (maxId == std::numeric_limits<int>::max()) ? 0 : maxId + 1;
    return true;
}

std::vector<Contact> FileStorage::loadAll() {
    return m_contacts;
}


bool FileStorage::saveAll() {
    const std::string tempName = m_fileName + ".tmp";
    std::ofstream file(tempName);

    if (!file) {
        return false;
    }

    for (const Contact &contact : m_contacts) {
        std::string dateText;
        if (!contact.birthDate.isEmpty()) {
            dateText = contact.birthDate.toString();
        }

        file << contact.id << ' '
             << std::quoted(contact.lastName) << ' '
             << std::quoted(contact.firstName) << ' '
             << std::quoted(contact.middleName) << ' '
             << std::quoted(contact.address) << ' '
             << std::quoted(dateText) << ' '
             << std::quoted(contact.email) << ' '
             << contact.phones.size();

        for (const PhoneNumber &phone : contact.phones) {
            std::string typeText;

            switch (phone.type) {
            case PhoneType::Work:
                typeText = "work";
                break;
            case PhoneType::Home:
                typeText = "home";
                break;
            case PhoneType::Office:
                typeText = "office";
                break;
            }

            file << ' ' << typeText << ' '
                 << std::quoted(phone.number);
        }

        file << '\n';
    }

    file.close();

    if (!file) {
        std::remove(tempName.c_str());
        return false;
    }

#ifdef _WIN32
    std::filesystem::path temporary =
        std::filesystem::u8path(tempName);
    std::filesystem::path destination =
        std::filesystem::u8path(m_fileName);

    bool replaced = MoveFileExW(
        temporary.c_str(),
        destination.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH
    ) != 0;
#else
    bool replaced =
        std::rename(tempName.c_str(), m_fileName.c_str()) == 0;
#endif

    if (!replaced) {
        std::remove(tempName.c_str());
        return false;
    }

    return true;
}

bool FileStorage::add(Contact &contact) {
    if (m_nextId == 0) {
        return false;
    }

    Contact saved = contact;
    saved.id = m_nextId;
    m_contacts.push_back(saved);

    if (!saveAll()) {
        m_contacts.pop_back();
        return false;
    }

    contact.id = saved.id;
    m_nextId = (saved.id == std::numeric_limits<int>::max()) ? 0 : saved.id + 1;
    return true;
}

bool FileStorage::update(const Contact &contact) {
    for (Contact &stored : m_contacts) {
        if (stored.id == contact.id) {
            Contact previous = stored;
            stored = contact;

            if (!saveAll()) {
                stored = previous;
                return false;
            }

            return true;
        }
    }

    return false;
}

bool FileStorage::remove(int id) {
    for (auto it = m_contacts.begin(); it != m_contacts.end(); ++it) {
        if (it->id == id) {
            Contact previous = *it;
            auto position = m_contacts.erase(it);

            if (!saveAll()) {
                m_contacts.insert(position, previous);
                return false;
            }

            return true;
        }
    }

    return false;
}