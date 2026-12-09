#include "mainwindow.h"
#include "filestorage.h"

#include <QApplication>
#include <QFileInfo>
#include <QMessageBox>

int main(int argc, char *argv[]) {
#ifdef Q_OS_MAC
    qputenv("QT_MAC_WANTS_LAYER", "1");
#endif

    QApplication app(argc, argv);

    QString path = QFileInfo(app.arguments().value(1, "contacts.txt")).absoluteFilePath();

    FileStorage storage(path.toStdString());
    PhoneBook book(&storage);

    if (!book.load()) {
        QMessageBox::critical(
            nullptr,
            "Ошибка чтения",
            "Не удалось открыть файл:\n" + path
        );
        return 1;
    }

    MainWindow window(book, path);
    window.show();

    return app.exec();
}