#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("WorkBench NewAge Shell");

    window.resize(1280, 720);

    auto *central = new QWidget();
    auto *layout = new QVBoxLayout(central);

    auto *title = new QLabel("WorkBench NewAge");
    title->setAlignment(Qt::AlignCenter);

    QFont font;
    font.setPointSize(24);
    font.setBold(true);
    title->setFont(font);

    auto *subtitle = new QLabel("Version 0.0.2\n\nWelcome to the future.");
    subtitle->setAlignment(Qt::AlignCenter);

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addStretch();

    window.setCentralWidget(central);

    window.show();

    return app.exec();
}
