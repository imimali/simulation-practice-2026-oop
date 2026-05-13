#include <QApplication>
#include <QPushButton>
#include "tests.h"
#include "ui.h"

int main(int argc, char *argv[]) {
    testAll();
    QApplication a(argc, argv);
    a.setFont(QFont("Comic Sans",16));
    Repository repo("skirts.txt");
    Service service{repo};
    UI ui{service};
    ui.show();
    return QApplication::exec();
}
