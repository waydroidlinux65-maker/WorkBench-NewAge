#include <QApplication>
#include <QMainWindow>
#include <QDir>
#include <QString>
#include <QDebug>

#include "WBDesktop.hpp"
#include "WBDisk.hpp"


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);


    QString appDir = QCoreApplication::applicationDirPath();

    QDir dir(appDir);
    dir.cdUp();
    QString projectRoot = dir.absolutePath();

    QString osPath = projectRoot + "/os";

    qDebug() << "App dir:" << appDir;
    qDebug() << "Project root:" << projectRoot;
    qDebug() << "OS path:" << osPath;


    WBDisk::getInstance().registerVolume(
        "WB:",
        osPath + "/WB",
        false,
        false
    );


    WBDisk::getInstance().registerVolume(
        "DF0:",
        osPath + "/DF0",
        false,
        true
    );


    QDir::setCurrent(projectRoot);

    qDebug() << "Current dir:" << QDir::currentPath();
    qDebug() << "WB: host path:" << WBDisk::getInstance().getHostPath("WB:");


    QMainWindow window;

    window.setWindowTitle(
        "WorkBench NewAge"
    );


    WBDesktop desktop;

    window.setCentralWidget(&desktop);

    window.resize(
        1280,
        720
    );


    window.show();


    return app.exec();
}
