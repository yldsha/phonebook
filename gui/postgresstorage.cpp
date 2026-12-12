#include "postgresstorage.h"

#include <QDate>
#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

#include <stdexcept>

PostgresStorage::PostgresStorage(const QSqlDatabase &database)
    : m_database(database) {
}

bool PostgresStorage::open() {
    if (!m_database.isOpen()) {
        return false;
    }

    if (!m_database.transaction()) {
        qWarning() << m_database.lastError().text();
        return false;
    }

    QSqlQuery query(m_database);

    bool contactsCreated = query.exec(
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id SERIAL PRIMARY KEY, "
        "last_name TEXT NOT NULL, "
        "first_name TEXT NOT NULL, "
        "middle_name TEXT NOT NULL DEFAULT '', "
        "address TEXT NOT NULL DEFAULT '', "
        "birth_date DATE, "
        "email TEXT NOT NULL)"
    );

    if (!contactsCreated) {
        qWarning() << query.lastError().text();
        m_database.rollback();
        return false;
    }

    bool phonesCreated = query.exec(
        "CREATE TABLE IF NOT EXISTS phones ("
        "contact_id INTEGER NOT NULL "
        "REFERENCES contacts(id) ON DELETE CASCADE, "
        "position INTEGER NOT NULL, "
        "type INTEGER NOT NULL CHECK (type BETWEEN 0 AND 2), "
        "number TEXT NOT NULL, "
        "PRIMARY KEY (contact_id, position))"
    );

    if (!phonesCreated) {
        qWarning() << query.lastError().text();
        m_database.rollback();
        return false;
    }

    if (!m_database.commit()) {
        qWarning() << m_database.lastError().text();
        m_database.rollback();
        return false;
    }

    return true;
}

std::vector<Contact> PostgresStorage::loadAll() {
    QSqlQuery query(m_database);

    bool loaded = query.prepare(
        "SELECT c.id, c.last_name, c.first_name, c.middle_name, "
        "c.address, c.birth_date, c.email, p.type, p.number "
        "FROM contacts c "
        "LEFT JOIN phones p ON p.contact_id = c.id "
        "ORDER BY c.id, p.position"
    ) && query.exec();

    if (!loaded) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }

    std::vector<Contact> contacts;

    while (query.next()) {
        int id = query.value(0).toInt();
        if (contacts.empty() || contacts.back().id != id) {
            Contact contact;
            contact.id = id;
            contact.lastName = query.value(1).toString().toStdString();
            contact.firstName = query.value(2).toString().toStdString();
            contact.middleName = query.value(3).toString().toStdString();
            contact.address = query.value(4).toString().toStdString();

            QDate date = query.value(5).toDate();
            if (date.isValid()) {
                contact.birthDate = {
                    date.day(),
                    date.month(),
                    date.year()
                };
            }

            contact.email = query.value(6).toString().toStdString();
            contacts.push_back(contact);
        }

        if (!query.value(8).isNull()) {
            PhoneNumber phone;
            phone.type = static_cast<PhoneType>(query.value(7).toInt());
            phone.number = query.value(8).toString().toStdString();
            contacts.back().phones.push_back(phone);
        }
    }

    if (query.lastError().isValid()) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }

    return contacts;
}

void PostgresStorage::bindContact(
    QSqlQuery &query,
    const Contact &contact
) {
    query.bindValue(":last", QString::fromStdString(contact.lastName));
    query.bindValue(":first", QString::fromStdString(contact.firstName));
    query.bindValue(":middle", QString::fromStdString(contact.middleName));
    query.bindValue(":address", QString::fromStdString(contact.address));
    query.bindValue(":email", QString::fromStdString(contact.email));

    if (contact.birthDate.isEmpty()) {
        query.bindValue(":birth", QVariant(QVariant::Date));
    } else {
        const Date &date = contact.birthDate;
        query.bindValue(":birth", QDate(date.year, date.month, date.day));
    }
}

bool PostgresStorage::writePhones(const Contact &contact) {
    QSqlQuery query(m_database);

    if (!query.prepare(
        "INSERT INTO phones (contact_id, position, type, number) "
        "VALUES (:id, :position, :type, :number)"
    )) {
        qWarning() << query.lastError().text();
        return false;
    }

    int position = 0;

    for (const PhoneNumber &phone : contact.phones) {
        query.bindValue(":id", contact.id);
        query.bindValue(":position", position);
        query.bindValue(":type", static_cast<int>(phone.type));
        query.bindValue(":number", QString::fromStdString(phone.number));

        if (!query.exec()) {
            qWarning() << query.lastError().text();
            return false;
        }

        ++position;
    }

    return true;
}

bool PostgresStorage::saveContact(Contact &contact, bool adding) {
    if (!m_database.transaction()) {
        return false;
    }

    Contact saved = contact;
    QSqlQuery query(m_database);

    QString sql;

    if (adding) {
        sql =
            "INSERT INTO contacts "
            "(last_name, first_name, middle_name, address, birth_date, email) "
            "VALUES (:last, :first, :middle, :address, :birth, :email) "
            "RETURNING id";
    } else {
        sql =
            "UPDATE contacts SET "
            "last_name = :last, first_name = :first, "
            "middle_name = :middle, address = :address, "
            "birth_date = :birth, email = :email "
            "WHERE id = :id RETURNING id";
    }

    if (!query.prepare(sql)) {
        qWarning() << query.lastError().text();
        m_database.rollback();
        return false;
    }

    bindContact(query, saved);

    if (!adding) {
        query.bindValue(":id", saved.id);
    }

    if (!query.exec() || !query.next()) {
        qWarning() << "Контакт не сохранён:" << query.lastError().text();
        m_database.rollback();
        return false;
    }

    saved.id = query.value(0).toInt();
    query.finish();

    if (!adding) {
        QSqlQuery removePhones(m_database);

        if (!removePhones.prepare(
            "DELETE FROM phones WHERE contact_id = :id"
        )) {
            qWarning() << removePhones.lastError().text();
            m_database.rollback();
            return false;
        }

        removePhones.bindValue(":id", saved.id);

        if (!removePhones.exec()) {
            qWarning() << removePhones.lastError().text();
            m_database.rollback();
            return false;
        }
    }

    if (!writePhones(saved)) {
        m_database.rollback();
        return false;
    }

    if (!m_database.commit()) {
        qWarning() << m_database.lastError().text();
        m_database.rollback();
        return false;
    }

    contact.id = saved.id;
    return true;
}

bool PostgresStorage::add(Contact &contact) {
    return saveContact(contact, true);
}

bool PostgresStorage::update(const Contact &contact) {
    Contact copy = contact;
    return saveContact(copy, false);
}

bool PostgresStorage::remove(int id) {
    QSqlQuery query(m_database);

    if (!query.prepare("DELETE FROM contacts WHERE id = :id")) {
        qWarning() << query.lastError().text();
        return false;
    }

    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << query.lastError().text();
        return false;
    }
    return query.numRowsAffected() == 1;
}