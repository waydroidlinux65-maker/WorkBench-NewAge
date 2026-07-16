#include "WBIcon.hpp"

#include <QFont>


WBIcon::WBIcon(
    QString name,
    QString image,
    QPoint position
)
{
    this->name = name;
    this->position = position;

    pixmap.load(image);


    if(pixmap.isNull())
    {
        qWarning(
            "Failed to load icon"
        );
    }
}


void WBIcon::draw(
    QPainter &painter
)
{

    if(selected)
    {
        painter.fillRect(
            QRect(
                position.x() - 6,
                position.y() - 6,
                pixmap.width() + 12,
                pixmap.height() + 30
            ),
            QColor(60,90,150)
        );
    }


    painter.drawPixmap(
        position,
        pixmap
    );


    QFont font;

    font.setPointSize(9);

    painter.setFont(font);


    painter.setPen(
        Qt::white
    );


    painter.drawText(
        position.x(),
        position.y() + pixmap.height() + 18,
        name
    );

}


bool WBIcon::contains(
    const QPoint &mousePos
) const
{

    QRect area(
        position,
        pixmap.size()
    );


    return area.contains(
        mousePos
    );

}


void WBIcon::setSelected(
    bool state
)
{
    selected = state;
}


bool WBIcon::isSelected() const
{
    return selected;
}
