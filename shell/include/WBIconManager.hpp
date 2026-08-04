#ifndef WBICONMANAGER_HPP
#define WBICONMANAGER_HPP


#include "WBIcon.hpp"

#include <vector>


class WBIconManager
{

public:

    void addIcon(
        WBIcon icon
    );


    void draw(
        QPainter &painter
    );


    void selectAt(
        QPoint position
    );


    bool containsIcon(
        const QPoint &position,
        const QString &name
    ) const;


private:

    std::vector<WBIcon> icons;

};


#endif
