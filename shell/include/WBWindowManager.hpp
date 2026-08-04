#ifndef WBWINDOWMANAGER_HPP
#define WBWINDOWMANAGER_HPP

#include "WBWindow.hpp"

#include <memory>
#include <vector>


class WBWindowManager
{

public:

    void addWindow(
        const std::shared_ptr<WBWindow> &window
    );


    void draw(
        QPainter &painter
    ) const;


    bool selectAt(
        const QPoint &position
    );


    bool handleMousePress(
        const QPoint &position
    );


    bool handleDoubleClick(
        const QPoint &position
    );


    QRect handleMouseMove(
        const QPoint &position
    );


    void handleMouseRelease();


    const std::vector<std::shared_ptr<WBWindow>> &getWindows() const;


private:

    std::vector<std::shared_ptr<WBWindow>> windows;

};


#endif
