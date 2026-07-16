#include "WBIconManager.hpp"


void WBIconManager::addIcon(
    WBIcon icon
)
{
    icons.push_back(icon);
}



void WBIconManager::draw(
    QPainter &painter
)
{

    for(auto &icon : icons)
    {
        icon.draw(
            painter
        );
    }

}



void WBIconManager::selectAt(
    QPoint position
)
{

    for(auto &icon : icons)
    {

        if(icon.contains(position))
        {
            icon.setSelected(true);
        }
        else
        {
            icon.setSelected(false);
        }

    }

}
