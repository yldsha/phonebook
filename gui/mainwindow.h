#pragma once

#include "phonebook.h"
#include <QMainWindow>

class QTableWidget;
class QLineEdit;

class MainWindow : public QMainWindow {
public:
    MainWindow(PhoneBook &book, const QString &path);

private:
    void refresh();
    int selectedId() const;

    PhoneBook &book;
    QTableWidget *table;

    QLineEdit *last;
    QLineEdit *first;
    QLineEdit *email;
    QLineEdit *phone;

    int sortColumn = -1;
    bool ascending = true;
};