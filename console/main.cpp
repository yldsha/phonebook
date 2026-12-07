#include "consoleui.h"
#include "filestorage.h"

#include <iostream>

int main() {
    FileStorage storage("contacts.txt");
    PhoneBook book(&storage);

    if (!book.load()) {
        std::cout << "Не удалось открыть справочник.\n";
        return 1;
    }

    ConsoleUI ui(book);
    ui.run();

    return 0;
}