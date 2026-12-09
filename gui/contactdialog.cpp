#include "contactdialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

static void addPhoneRow(QTableWidget *table, const PhoneNumber &phone) {
    int row = table->rowCount();
    table->insertRow(row);

    auto *type = new QComboBox(table);
    type->addItem("Рабочий", static_cast<int>(PhoneType::Work));
    type->addItem("Домашний", static_cast<int>(PhoneType::Home));
    type->addItem("Служебный", static_cast<int>(PhoneType::Office));
    type->setCurrentIndex(type->findData(static_cast<int>(phone.type)));

    auto *number = new QLineEdit(QString::fromStdString(phone.number), table);

    table->setCellWidget(row, 0, type);
    table->setCellWidget(row, 1, number);
}

ContactDialog::ContactDialog(PhoneBook &book, const Contact &initial, QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(initial.id == 0 ? "Добавить контакт" : "Редактировать контакт");

    auto *layout = new QVBoxLayout(this);
    auto *form = new QFormLayout;
    layout->addLayout(form);

    // Для нового контакта поля будут пустыми.
    // При редактировании берём прежние значения из initial.
    auto addField = [form](const QString &label, const std::string &value) {
        auto *edit = new QLineEdit(QString::fromStdString(value));
        form->addRow(label, edit);
        return edit;
    };

    auto *last = addField("Фамилия *", initial.lastName);
    auto *first = addField("Имя *", initial.firstName);
    auto *middle = addField("Отчество", initial.middleName);
    auto *address = addField("Адрес", initial.address);
    auto *email = addField("Email *", initial.email);

    auto *hasDate = new QCheckBox("Указать дату рождения");
    auto *date = new QDateEdit;

    date->setCalendarPopup(true);
    date->setDisplayFormat("dd.MM.yyyy");
    date->setDateRange(QDate(1, 1, 1), QDate::currentDate().addDays(-1));
    date->setDate(QDate::currentDate().addDays(-1));

    if (!initial.birthDate.isEmpty()) {
        const Date &d = initial.birthDate;
        date->setDate(QDate(d.year, d.month, d.day));
        hasDate->setChecked(true);
    }

    date->setEnabled(hasDate->isChecked());
    connect(hasDate, &QCheckBox::toggled, date, &QWidget::setEnabled);
    form->addRow(hasDate, date);

    auto *phones = new QTableWidget(0, 2);
    phones->setHorizontalHeaderLabels({"Тип", "Номер телефона *"});
    phones->horizontalHeader()->setStretchLastSection(true);

    for (const PhoneNumber &phone : initial.phones) {
        addPhoneRow(phones, phone);
    }

    if (initial.phones.empty()) {
        addPhoneRow(phones, PhoneNumber{});
    }

    layout->addWidget(phones);

    auto *buttons = new QHBoxLayout;
    auto *plus = new QPushButton("+ Телефон");
    auto *minus = new QPushButton("Удалить строку");

    buttons->addWidget(plus);
    buttons->addWidget(minus);
    layout->addLayout(buttons);

    connect(plus, &QPushButton::clicked, this, [phones] {
        addPhoneRow(phones, PhoneNumber{});
    });

    connect(minus, &QPushButton::clicked, this, [phones] {
        int row = phones->currentRow();
        if (row >= 0) {
            phones->removeRow(row);
        }
    });

    auto *actions = new QDialogButtonBox(
        QDialogButtonBox::Save | QDialogButtonBox::Cancel
    );
    layout->addWidget(actions);

    connect(actions, &QDialogButtonBox::rejected, this, &QDialog::reject);

    connect(actions, &QDialogButtonBox::accepted, this, [=, &book] {
        Contact contact;
        contact.id = initial.id;
        contact.lastName = last->text().toStdString();
        contact.firstName = first->text().toStdString();
        contact.middleName = middle->text().toStdString();
        contact.address = address->text().toStdString();
        contact.email = email->text().toStdString();

        if (hasDate->isChecked()) {
            QDate d = date->date();
            contact.birthDate = {d.day(), d.month(), d.year()};
        }

        for (int row = 0; row < phones->rowCount(); ++row) {
            auto *type = qobject_cast<QComboBox *>(phones->cellWidget(row, 0));
            auto *number = qobject_cast<QLineEdit *>(phones->cellWidget(row, 1));

            PhoneNumber phone;
            phone.type = static_cast<PhoneType>(type->currentData().toInt());
            phone.number = number->text().toStdString();
            contact.phones.push_back(phone);
        }

        std::string error;
        bool saved;

        if (contact.id == 0) {
            saved = book.addContact(contact, error);
        } else {
            saved = book.updateContact(contact, error);
        }

        if (saved) {
            accept();
        } else {
            QMessageBox::warning(
                this,
                "Контакт не сохранён",
                QString::fromStdString(error)
            );
        }
    });
}