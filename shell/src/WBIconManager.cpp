#include "WBIconManager.hpp"


bool WBIconManager::containsIcon(
    const QPoint &position,
    const QString &name
) const
{
    for(const auto &icon : icons)
    {
        if(icon.iconName() == name && icon.contains(position))
        {
            return true;
        }
    }

    return false;
}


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
