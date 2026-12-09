#include "mainwindow.h"
#include "filestorage.h"

#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QSettings>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

int main(int argc, char *argv[]) {
#ifdef Q_OS_MAC
    qputenv("QT_MAC_WANTS_LAYER", "1");
#endif

    QApplication app(argc, argv);

    // Первый аргумент программы теперь указывает на config.ini.
    QString configPath = app.arguments().value(1, "config.ini");
    QFileInfo configFile(configPath);

    if (!configFile.isFile()) {
        QMessageBox::critical(
            nullptr,
            "Конфигурация",
            "Не найден файл:\n" + configFile.absoluteFilePath()
        );
        return 1;
    }

    QSettings config(configFile.absoluteFilePath(), QSettings::IniFormat);
    QString mode = config.value("storage").toString().trimmed();

    if (mode == "postgres") {
        QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");

        if (!db.isValid()) {
            QMessageBox::critical(
                nullptr,
                "PostgreSQL",
                "Qt не смог загрузить драйвер QPSQL."
            );
            return 1;
        }

        db.setHostName(config.value("postgres/host").toString());
        db.setPort(config.value("postgres/port", 5432).toInt());
        db.setDatabaseName(config.value("postgres/database").toString());
        db.setUserName(config.value("postgres/user").toString());
        db.setPassword(config.value("postgres/password").toString());

        if (!db.open()) {
            QMessageBox::critical(
                nullptr,
                "Ошибка подключения",
                db.lastError().text()
            );
            return 1;
        }

        QSqlQuery query(db);
        if (!query.prepare("SELECT current_database(), current_user")
            || !query.exec()
            || !query.next()) {
            QMessageBox::critical(
                nullptr,
                "Ошибка запроса",
                query.lastError().text()
            );
            return 1;
        }

        QString database = query.value(0).toString();
        QString user = query.value(1).toString();

        QMessageBox::information(
            nullptr,
            "Подключение установлено",
            "База: " + database + "\nПользователь: " + user
        );
        return 0;
    }

    if (mode != "file") {
        QMessageBox::critical(
            nullptr,
            "Конфигурация",
            "В config.ini укажи storage=file или storage=postgres."
        );
        return 1;
    }

    // contacts.txt ищем относительно config.ini.
    QString fileName = config.value("file/path", "contacts.txt").toString();
    QString path = configFile.absoluteDir().absoluteFilePath(fileName);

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