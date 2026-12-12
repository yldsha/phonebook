#pragma once

#include "contactStorage.h"

#include <QSqlDatabase>

class QSqlQuery;

class PostgresStorage : public ContactStorage {
public:
    explicit PostgresStorage(const QSqlDatabase &database);

    bool open() override;
    std::vector<Contact> loadAll() override;
    bool add(Contact &contact) override;
    bool update(const Contact &contact) override;
    bool remove(int id) override;

private:
    void bindContact(QSqlQuery &query, const Contact &contact);
    bool writePhones(const Contact &contact);
    bool saveContact(Contact &contact, bool adding);

    QSqlDatabase m_database;
};