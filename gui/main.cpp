#include <QApplication>
#include <QHeaderView>
#include <QMainWindow>
#include <QTableWidget>

int main(int argc, char *argv[]) {
#ifdef Q_OS_MAC
    qputenv("QT_MAC_WANTS_LAYER", "1");
#endif

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Телефонный справочник");
    window.resize(900, 450);

    QTableWidget *table = new QTableWidget(0, 7, &window);
    table->setHorizontalHeaderLabels({
        "Фамилия", "Имя", "Отчество", "Адрес",
        "Дата рождения", "Email", "Телефоны"
    });
    table->horizontalHeader()->setStretchLastSection(true);

    window.setCentralWidget(table);
    window.show();

    return app.exec();
}