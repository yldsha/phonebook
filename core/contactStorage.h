#pragma once

#include <vector>
#include "contact.h"


class ContactStorage {
public:
    virtual ~ContactStorage() = default;

    virtual bool open() = 0;                         
    virtual std::vector<Contact> loadAll() = 0;       // прочитать все контакты
    virtual bool add(Contact &contact) = 0;           // добавить контакт
    virtual bool update(const Contact &contact) = 0;  // изменить существующий 
    virtual bool remove(int id) = 0;                  // удалить по id
};