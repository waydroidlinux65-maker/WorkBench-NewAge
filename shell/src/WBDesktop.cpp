#include "WBDesktop.hpp"
#include "WBTheme.hpp"

#include <QPainter>
#include <QFont>


WBDesktop::WBDesktop(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(1280, 720);

    // Prevent unnecessary background clearing
    setAutoFillBackground(false);
}


void WBDesktop::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    /*
     * Desktop background
     */
    painter.fillRect(
        rect(),
        WBTheme::desktopBackground()
    );


    /*
     * Top WorkBench style bar
     */
    const int barHeight = 24;

    painter.fillRect(
        0,
        0,
        width(),
        barHeight,
        WBTheme::desktopBar()
    );


    /*
     * Bar border
     */
    painter.setPen(
        WBTheme::border()
    );

    painter.drawLine(
        0,
        barHeight,
        width(),
        barHeight
    );


    /*
     * Desktop title
     */
    painter.setPen(
        WBTheme::text()
    );

    QFont titleFont;

    titleFont.setPointSize(16);
    titleFont.setBold(true);

    painter.setFont(titleFont);


    painter.drawText(
        20,
        80,
        "WorkBench NewAge"
    );


    /*
     * Version information
     */
    QFont infoFont;

    infoFont.setPointSize(10);

    painter.setFont(infoFont);


    painter.drawText(
        20,
        105,
        "Desktop Shell v0.0.3"
    );


    /*
     * Future:
     *
     * - Draw icons
     * - Draw windows
     * - Draw menus
     * - Draw gadgets
     */
}
