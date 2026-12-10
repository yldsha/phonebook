#include "mainwindow.h"
#include "filestorage.h"
#include "postgresstorage.h"

#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QSettings>
#include <QSqlDatabase>
#include <QSqlError>
#include <QFile>

#include <exception>
#include <memory>

int main(int argc, char *argv[]) {
#ifdef Q_OS_MAC
    qputenv("QT_MAC_WANTS_LAYER", "1");
#endif

    QApplication app(argc, argv);

    QString configPath = app.arguments().value(1, "config.ini");
    QFileInfo configFile(configPath);
    QFile styleFile(configFile.absoluteDir().filePath("style.qss"));

    if (styleFile.open(QIODevice::ReadOnly)) {
        app.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    }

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

    QSqlDatabase database;
    std::unique_ptr<ContactStorage> storage;
    QString source;

    if (mode == "file") {
        QString name = config.value("file/path", "contacts.txt").toString();
        QString path = configFile.absoluteDir().absoluteFilePath(name);

        storage = std::make_unique<FileStorage>(path.toStdString());
        source = path;
    } else if (mode == "postgres") {
        database = QSqlDatabase::addDatabase("QPSQL");

        if (!database.isValid()) {
            QMessageBox::critical(
                nullptr,
                "PostgreSQL",
                "Не удалось загрузить драйвер QPSQL."
            );
            return 1;
        }

        database.setHostName(config.value("postgres/host").toString());
        database.setPort(config.value("postgres/port", 5432).toInt());
        database.setDatabaseName(config.value("postgres/database").toString());
        database.setUserName(config.value("postgres/user").toString());
        database.setPassword(config.value("postgres/password").toString());
        database.setConnectOptions("connect_timeout=5");

        if (!database.open()) {
            QMessageBox::critical(
                nullptr,
                "Подключение",
                database.lastError().text()
            );
            return 1;
        }

        storage = std::make_unique<PostgresStorage>(database);
        source = "PostgreSQL / " + database.databaseName();
    } else {
        QMessageBox::critical(
            nullptr,
            "Конфигурация",
            "Укажи storage=file или storage=postgres."
        );
        return 1;
    }

    PhoneBook book(storage.get());

    try {
        if (!book.load()) {
            QMessageBox::critical(
                nullptr,
                "Хранилище",
                "Не удалось открыть хранилище. Подробности — в выводе приложения."
            );
            return 1;
        }
    } catch (const std::exception &error) {
        QMessageBox::critical(
            nullptr,
            "Ошибка чтения",
            QString::fromUtf8(error.what())
        );
        return 1;
    }

    MainWindow window(book, source);
    window.show();

    return app.exec();
}