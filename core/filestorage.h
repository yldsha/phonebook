#pragma once

#include <string>
#include <vector>
#include "contactStorage.h"

class FileStorage : public ContactStorage {
public:
    explicit FileStorage(const std::string &fileName);

    bool open() override;
    std::vector<Contact> loadAll() override;
    bool add(Contact &contact) override;
    bool update(const Contact &contact) override;
    bool remove(int id) override;

private:
    bool saveAll();                  // переписать файл целиком из m_contacts

    std::string m_fileName;
    std::vector<Contact> m_contacts; // копия содержимого файла в памяти
    int m_nextId = 1;                // номер для следующего нового контакта
};