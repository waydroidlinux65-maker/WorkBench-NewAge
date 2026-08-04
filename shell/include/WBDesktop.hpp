#ifndef WBDESKTOP_HPP
#define WBDESKTOP_HPP


#include <QWidget>

#include "WBTopBar.hpp"
#include "WBIconManager.hpp"
#include "WBWindowManager.hpp"
#include "WBFileManager.hpp"

#include <QElapsedTimer>
#include <vector>
#include <memory>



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


    void mouseDoubleClickEvent(
        QMouseEvent *event
    ) override;


    void mouseMoveEvent(
        QMouseEvent *event
    ) override;


    void mouseReleaseEvent(
        QMouseEvent *event
    ) override;


private:

    void openDirectoryInWindow(
        std::shared_ptr<WBWindow> window,
        const QString &amigaPath
    );


    void checkPendingDirectories();


    WBTopBar topBar;

    WBIconManager iconManager;

    WBWindowManager windowManager;

    WBFileManager fileManager;

    std::vector<WBFileManager::FileInfo> desktopFiles;

    QElapsedTimer clickTimer;
    QPoint lastClickPosition;
    QString lastClickedIcon;

};



#endif
