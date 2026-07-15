#ifndef WBTHEME_HPP
#define WBTHEME_HPP

#include <QColor>

class WBTheme
{
public:

    // Classic Workbench style desktop blue
    static QColor desktopBackground()
    {
        return QColor("#0055AA");
    }


    // Top bar / title strip
    static QColor desktopBar()
    {
        return QColor("#AAAAAA");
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
};

#endif
