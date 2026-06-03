#include <QApplication>
#include "homewindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle(QStringLiteral("Fusion"));

    HomeWindow w;
    w.show();

    return app.exec();
}