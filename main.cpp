#include <QApplication>
#include <QFont>
#include "logindialog.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{

    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling, true);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps, true);

    QApplication app(argc, argv);

    QFont globalFont("Microsoft YaHei", 10);
    app.setFont(globalFont);

        MainWindow w;
        w.showMaximized();

        return app.exec();
//    LoginDialog login;
//    if (login.exec() == QDialog::Accepted) {
//        MainWindow w;
//        w.showMaximized();
//        return app.exec();
//    }

    return 0;

}
