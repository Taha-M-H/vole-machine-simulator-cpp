#include <QApplication>
#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    MainWindow w;
    w.show();
    if (argc > 1) w.openFile(QString::fromLocal8Bit(argv[1]));
    return app.exec();
}
