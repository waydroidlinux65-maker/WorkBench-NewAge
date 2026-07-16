#ifndef WBICON_HPP
#define WBICON_HPP

#include <QString>
#include <QPoint>
#include <QPixmap>
#include <QPainter>


class WBIcon
{

public:

    WBIcon(
        QString name,
        QString image,
        QPoint position
    );


    void draw(QPainter &painter);


    bool contains(
        const QPoint &mousePos
    ) const;


    void setSelected(
        bool state
    );


    bool isSelected() const;


private:

    QString name;

    QPixmap pixmap;

    QPoint position;

    bool selected = false;

};


#endif
