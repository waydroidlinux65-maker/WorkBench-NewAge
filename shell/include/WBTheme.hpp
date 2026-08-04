#ifndef WBTHEME_HPP
#define WBTHEME_HPP

#include <QColor>

class WBTheme
{
public:

    // Classic Workbench style desktop blue
    static QColor desktopBackground()
    {
        return QColor("#0055CC");
    }


    // Top bar / title strip
    static QColor desktopBar()
    {
        return QColor("#C0C0C0");
    }


    // Main text
    static QColor text()
    {
        return QColor("#FFFFFF");
    }


    // Black borders and outlines
    static QColor border()
    {
        return QColor("#000000");
    }


    // Window title text
    static QColor titleText()
    {
        return QColor("#000000");
    }


    // Workbench-style window chrome
    static QColor windowFace()
    {
        return QColor("#D8D8D8");
    }


    static QColor windowInset()
    {
        return QColor("#FFFFFF");
    }


    static QColor windowShadow()
    {
        return QColor("#707070");
    }


    static QColor windowActiveTitle()
    {
        return QColor("#0000AA");
    }


    static QColor windowInactiveTitle()
    {
        return QColor("#808080");
    }
};

#endif
