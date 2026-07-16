#ifndef WBDESKTOP_HPP
#define WBDESKTOP_HPP


#include <QWidget>

#include "WBTopBar.hpp"
#include "WBIconManager.hpp"



class WBDesktop : public QWidget
{

    Q_OBJECT


public:

    explicit WBDesktop(
        QWidget *parent = nullptr
    );


protected:

    void paintEvent(
        QPaintEvent *event
    ) override;


    void mousePressEvent(
        QMouseEvent *event
    ) override;


private:

    WBTopBar topBar;

    WBIconManager iconManager;

};



#endif
