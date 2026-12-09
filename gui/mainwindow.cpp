#include "mainwindow.h"
#include "contactdialog.h"

#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(PhoneBook &book, const QString &path)
    : book(book) {
    setWindowTitle("Телефонный справочник");
    resize(960, 480);

    auto *panel = new QWidget;
    setCentralWidget(panel);

    auto *layout = new QVBoxLayout(panel);

    // Поля поиска располагаются в одну строку над таблицей.
    auto *filters = new QHBoxLayout;
    layout->addLayout(filters);

    auto filter = [filters](const QString &hint) {
        auto *edit = new QLineEdit;
        edit->setPlaceholderText(hint);
        edit->setClearButtonEnabled(true);
        filters->addWidget(edit);
        return edit;
    };

    last = filter("Поиск по фамилии");
    first = filter("Поиск по имени");
    email = filter("Поиск по email");
    phone = filter("Поиск по телефону");

    table = new QTableWidget(0, 7);
    table->setHorizontalHeaderLabels({
        "Фамилия", "Имя", "Отчество", "Адрес",
        "Дата рождения", "Email", "Телефоны"
    });

    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto *header = table->horizontalHeader();
    header->setSectionsClickable(true);
    header->setStretchLastSection(true);

    layout->addWidget(table);

    // Кнопки под таблицей.
    auto *actions = new QHBoxLayout;
    layout->addLayout(actions);

    auto *add = new QPushButton("Добавить");
    auto *edit = new QPushButton("Редактировать");
    auto *remove = new QPushButton("Удалить");

    actions->addWidget(add);
    actions->addWidget(edit);
    actions->addWidget(remove);

    connect(add, &QPushButton::clicked, this, [this] {
        ContactDialog dialog(this->book, Contact{}, this);

        if (dialog.exec() == QDialog::Accepted) {
            refresh();
        }
    });

    connect(edit, &QPushButton::clicked, this, [this] {
        const Contact *contact = this->book.findById(selectedId());
        if (!contact) {
            return;
        }

        ContactDialog dialog(this->book, *contact, this);
        if (dialog.exec() == QDialog::Accepted) {
            refresh();
        }
    });

    connect(remove, &QPushButton::clicked, this, [this] {
        int id = selectedId();
        const Contact *contact = this->book.findById(id);
        if (!contact) {
            return;
        }

        QString question =
            "Удалить контакт " + QString::fromStdString(contact->fullName()) + "?";

        auto answer = QMessageBox::question(
            this,
            "Удаление",
            question,
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
        );

        if (answer != QMessageBox::Yes) {
            return;
        }

        if (!this->book.removeContact(id)) {
            QMessageBox::warning(this, "Ошибка", "Удаление не удалось.");
        }

        refresh();
    });

    edit->setEnabled(false);
    remove->setEnabled(false);

    connect(table, &QTableWidget::itemSelectionChanged, this, [=] {
        bool selected = !table->selectedItems().isEmpty();
        edit->setEnabled(selected);
        remove->setEnabled(selected);
    });

    // Изменение любого из четырёх полей запускает поиск.
    for (auto *input : {last, first, email, phone}) {
        connect(input, &QLineEdit::textChanged, this, [this] {
            refresh();
        });
    }

    // Первый щелчок сортирует по возрастанию.
    // Повторный щелчок по той же колонке меняет направление.
    connect(header, &QHeaderView::sectionClicked, this, [this, header](int column) {
        ascending = column != sortColumn || !ascending;
        sortColumn = column;

        header->setSortIndicator(
            column,
            ascending ? Qt::AscendingOrder : Qt::DescendingOrder
        );
        header->setSortIndicatorShown(true);

        refresh();
    });

    statusBar()->showMessage("Хранилище: " + path);
    refresh();
}

int MainWindow::selectedId() const {
    auto *item = table->item(table->currentRow(), 0);

    if (!item) {
        return 0;
    }

    return item->data(Qt::UserRole).toInt();
}

void MainWindow::refresh() {
    const ContactField fields[] = {
        ContactField::LastName,
        ContactField::FirstName,
        ContactField::MiddleName,
        ContactField::Address,
        ContactField::BirthDate,
        ContactField::Email,
        ContactField::Phone
    };

    if (sortColumn >= 0) {
        book.sortBy(fields[sortColumn], ascending);
    }

    SearchQuery query;
    query.lastName = last->text().toStdString();
    query.firstName = first->text().toStdString();
    query.email = email->text().toStdString();
    query.phone = phone->text().toStdString();

    table->setRowCount(0);

    for (const Contact &contact : book.search(query)) {
        QStringList numbers;

        for (const PhoneNumber &number : contact.phones) {
            QString type;

            switch (number.type) {
            case PhoneType::Work:
                type = "раб.";
                break;
            case PhoneType::Home:
                type = "дом.";
                break;
            case PhoneType::Office:
                type = "служ.";
                break;
            }

            numbers << type + " " + QString::fromStdString(number.number);
        }

        QString dateText;
        if (!contact.birthDate.isEmpty()) {
            dateText = QString::fromStdString(contact.birthDate.toString());
        }

        QStringList cells = {
            QString::fromStdString(contact.lastName),
            QString::fromStdString(contact.firstName),
            QString::fromStdString(contact.middleName),
            QString::fromStdString(contact.address),
            dateText,
            QString::fromStdString(contact.email),
            numbers.join(", ")
        };

        int row = table->rowCount();
        table->insertRow(row);

        for (int col = 0; col < cells.size(); ++col) {
            auto *item = new QTableWidgetItem(cells[col]);
            if (col == 0) {
                item->setData(Qt::UserRole, contact.id);
            }

            table->setItem(row, col, item);
        }
    }
}