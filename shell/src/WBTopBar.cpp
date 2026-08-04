#include "WBTopBar.hpp"
#include "WBTheme.hpp"
#include "WBSystemInfo.hpp"

#include <QFont>


WBTopBar::WBTopBar()
{
    osName = "WorkBench NewAge.";
    version = "Version 0.1.0 Alpha";
}


void WBTopBar::draw(
    QPainter &painter,
    int width
)
{
    const int height = 24;


    // ------------------------------------------------
    // Background
    // ------------------------------------------------

    painter.fillRect(
        0,
        0,
        width,
        height,
        WBTheme::desktopBar()
    );


    // ------------------------------------------------
    // Bottom border
    // ------------------------------------------------

    painter.setPen(
        WBTheme::border()
    );

    painter.drawLine(
        0,
        height,
        width,
        height
    );


    // ------------------------------------------------
    // Font
    // ------------------------------------------------

    QFont font("Sans");

    font.setPointSize(10);
    font.setBold(true);

    painter.setFont(font);

    painter.setPen(
        WBTheme::titleText()
    );


    int textY = 16;


    // ------------------------------------------------
    // Left side: OS name + version
    // ------------------------------------------------

    painter.drawText(
        8,
        textY,
        osName
    );


    int nameWidth =
        painter.fontMetrics().horizontalAdvance(osName);


    // Adjust this value for more/less spacing
    constexpr int titleSpacing = 25;


    painter.drawText(
        8 + nameWidth + titleSpacing,
        textY,
        version
    );


    // ------------------------------------------------
    // Centre: Free Memory
    // ------------------------------------------------
    uint64_t freeMemory =
    WBSystemInfo::freeMemoryBytes();


    QString memory =
        QString(
            "Free Memory: %1 Bytes"
        )
        .arg(freeMemory);
    
    int memoryWidth =
        painter.fontMetrics().horizontalAdvance(memory);


    painter.drawText(
        (width / 2) - (memoryWidth / 2),
        textY,
        memory
    );


    // ------------------------------------------------
    // Workbench style gadgets
    // ------------------------------------------------

    painter.drawRect(
        width - 50,
        5,
        12,
        12
    );


    painter.drawRect(
        width - 28,
        5,
        12,
        12
    );
}
