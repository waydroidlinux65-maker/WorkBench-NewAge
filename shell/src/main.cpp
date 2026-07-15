#include <QApplication>
#include <QMainWindow>

#include "WBDesktop.hpp"


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);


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
