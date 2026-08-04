#include "WBWindowManager.hpp"

#include <algorithm>


void WBWindowManager::addWindow(
    const std::shared_ptr<WBWindow> &window
)
{
    if(window)
    {
        windows.push_back(window);
    }
}



void WBWindowManager::draw(
    QPainter &painter
) const
{
    for(const auto &window : windows)
    {
        if(window)
        {
            window->draw(painter);
        }
    }
}



bool WBWindowManager::selectAt(
    const QPoint &position
)
{
    for(auto it = windows.rbegin(); it != windows.rend(); ++it)
    {
        const auto &window = *it;

        if(window && !window->isClosed() && window->contains(position))
        {
            for(auto &candidate : windows)
            {
                if(candidate)
                {
                    candidate->setActive(candidate.get() == window.get());
                }
            }

            return true;
        }
    }


    for(auto &window : windows)
    {
        if(window)
        {
            window->setActive(false);
        }
    }

    return false;
}



bool WBWindowManager::handleMousePress(
    const QPoint &position
)
{
    for(auto it = windows.rbegin(); it != windows.rend(); ++it)
    {
        auto &window = *it;

        if(window && !window->isClosed() && window->contains(position))
        {
            for(auto &candidate : windows)
            {
                if(candidate)
                {
                    candidate->setActive(candidate.get() == window.get());
                }
            }

            return window->handleMousePress(position);
        }
    }

    return false;
}



bool WBWindowManager::handleDoubleClick(
    const QPoint &position
)
{
    for(auto it = windows.rbegin(); it != windows.rend(); ++it)
    {
        auto &window = *it;

        if(window && !window->isClosed() && window->contains(position))
        {
            return window->handleDoubleClick(position);
        }
    }

    return false;
}



QRect WBWindowManager::handleMouseMove(
    const QPoint &position
)
{
    QRect dirtyRect;

    for(auto &window : windows)
    {
        if(window && !window->isClosed())
        {
            const QRect before = window->geometry();
            window->handleMouseMove(position);

            if(window->isDragging())
            {
                const QRect after = window->geometry();
                const QRect combined = before.united(after);

                if(dirtyRect.isEmpty())
                {
                    dirtyRect = combined;
                }
                else
                {
                    dirtyRect = dirtyRect.united(combined);
                }
            }
        }
    }

    return dirtyRect;
}



void WBWindowManager::handleMouseRelease()
{
    for(auto &window : windows)
    {
        if(window && !window->isClosed())
        {
            window->handleMouseRelease();
        }
    }
}



const std::vector<std::shared_ptr<WBWindow>> &WBWindowManager::getWindows() const
{
    return windows;
}
