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


    WBIcon(
        QString name,
        QString image,
        QPoint position,
        QString amigaPath,
        bool isDirectory
    );


    void draw(QPainter &painter) const;


    bool contains(
        const QPoint &mousePos
    ) const;


    void setSelected(
        bool state
    );


    bool isSelected() const;


    QString iconName() const;


    QPoint position() const;


    QString amigaPath() const;


    bool isDirectory() const;


private:

    QString name;

    QPixmap pixmap;

    QPoint pos;

    bool selected = false;

    QString amigaPathValue;

    bool isDir = false;

};


#endif
