#include "WBIcon.hpp"

#include "WBTheme.hpp"

#include <QFont>


WBIcon::WBIcon(
    QString name,
    QString image,
    QPoint position
)
    : name(name), pos(position), amigaPathValue(""), isDir(false)
{
    pixmap.load(image);

    if(pixmap.isNull())
    {
        qWarning("Failed to load icon");
    }
}



WBIcon::WBIcon(
    QString name,
    QString image,
    QPoint position,
    QString amigaPath,
    bool isDirectory
)
    : name(name), pos(position), amigaPathValue(amigaPath), isDir(isDirectory)
{
    pixmap.load(image);

    if(pixmap.isNull())
    {
        qWarning("Failed to load icon");
    }
}



void WBIcon::draw(
    QPainter &painter
) const
{
    if(selected)
    {
        painter.fillRect(
            QRect(
                pos.x() - 6,
                pos.y() - 6,
                pixmap.width() + 12,
                pixmap.height() + 30
            ),
            QColor(60,90,150)
        );
    }

    painter.drawPixmap(pos, pixmap);

    QFont font;
    font.setPointSize(9);
    painter.setFont(font);

    painter.setPen(Qt::black);

    painter.drawText(
        pos.x(),
        pos.y() + pixmap.height() + 18,
        name
    );
}



bool WBIcon::contains(
    const QPoint &mousePos
) const
{
    QRect area(pos, pixmap.size());
    return area.contains(mousePos);
}



void WBIcon::setSelected(bool state)
{
    selected = state;
}



bool WBIcon::isSelected() const
{
    return selected;
}



QString WBIcon::iconName() const
{
    return name;
}



QPoint WBIcon::position() const
{
    return pos;
}



QString WBIcon::amigaPath() const
{
    return amigaPathValue;
}



bool WBIcon::isDirectory() const
{
    return isDir;
}
