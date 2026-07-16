#include "WBDesktop.hpp"
#include "WBTheme.hpp"

#include <QPainter>
#include <QMouseEvent>



WBDesktop::WBDesktop(
    QWidget *parent
)
    : QWidget(parent)
{

    setMinimumSize(
        1280,
        720
    );


    setAutoFillBackground(false);



    iconManager.addIcon(
        WBIcon(
            "System",
            "../assets/icons/system.png",
            QPoint(40,60)
        )
    );

}



void WBDesktop::paintEvent(
    QPaintEvent *event
)
{

    Q_UNUSED(event);


    QPainter painter(this);



    painter.fillRect(
        rect(),
        WBTheme::desktopBackground()
    );



    topBar.draw(
        painter,
        width()
    );



    iconManager.draw(
        painter
    );

}



void WBDesktop::mousePressEvent(
    QMouseEvent *event
)
{

    iconManager.selectAt(
        event->position().toPoint()
    );


    update();

}
