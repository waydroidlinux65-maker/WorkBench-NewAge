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


private:

    std::vector<WBIcon> icons;

};


#endif
