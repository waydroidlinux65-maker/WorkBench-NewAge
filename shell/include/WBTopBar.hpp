#ifndef WBTOPBAR_HPP
#define WBTOPBAR_HPP

#include <QString>
#include <QPainter>


class WBTopBar
{

public:

    WBTopBar();

    void draw(
        QPainter &painter,
        int width
    );


private:

    QString osName;
    QString version;

};


#endif
