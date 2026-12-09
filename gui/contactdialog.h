#pragma once

#include "phonebook.h"
#include <QDialog>

class ContactDialog : public QDialog {
public:
    ContactDialog(PhoneBook &book, const Contact &initial, QWidget *parent);
};