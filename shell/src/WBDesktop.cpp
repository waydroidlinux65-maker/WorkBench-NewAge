#include "WBDesktop.hpp"
#include "WBTheme.hpp"
#include "WBDisk.hpp"
#include "WBPath.hpp"
#include "WBFileManager.hpp"

#include <QPainter>
#include <QMouseEvent>
#include <memory>
#include <QDebug>


WBDesktop::WBDesktop(
    QWidget *parent
)
    : QWidget(parent)
{

    setMinimumSize(
        1280,
        720
    );


    setAutoFillBackground(false);


    QString basePath = "./assets/icons/";


    qDebug() << "Scanning WB: for files...";


    desktopFiles = fileManager.scanAmigaDirectory(
        "WB:",
        basePath
    );


    qDebug() << "Found" << desktopFiles.size() << "files in WB:";


    for(const auto &file : desktopFiles)
    {
        qDebug() << "  -" << file.name << "(" << (file.isDirectory ? "dir" : "file") << ") path:" << file.path << "icon:" << file.iconPath;

        iconManager.addIcon(
            WBIcon(
                file.name,
                file.iconPath,
                file.position,
                file.amigaPath,
                file.isDirectory
            )
        );
    }

}



void WBDesktop::paintEvent(
    QPaintEvent *event
)
{

    Q_UNUSED(event);


    QPainter painter(this);



    painter.fillRect(
        rect(),
        WBTheme::desktopBackground()
    );



    topBar.draw(
        painter,
        width()
    );



    iconManager.draw(
        painter
    );


    windowManager.draw(
        painter
    );

}



void WBDesktop::mousePressEvent(
    QMouseEvent *event
)
{
    const QPoint position = event->position().toPoint();

    if(!windowManager.handleMousePress(position))
    {
        if(!windowManager.selectAt(position))
        {
            iconManager.selectAt(position);


            if(clickTimer.isValid() && clickTimer.elapsed() < 250 && (position - lastClickPosition).manhattanLength() < 16)
            {

            }
            else
            {
                clickTimer.restart();
                lastClickPosition = position;
            }
        }
    }


    update();

}



void WBDesktop::mouseDoubleClickEvent(
    QMouseEvent *event
)
{
    const QPoint position = event->position().toPoint();



    for(const auto &file : desktopFiles)
    {

        QRect iconArea(
            file.position.x() - 4,
            file.position.y() - 4,
            72,
            90
        );


        if(iconArea.contains(position))
        {

            if(file.isDirectory)
            {

                QString amigaPath = file.amigaPath;

                qDebug() << "Double-clicked:" << amigaPath;


                auto dirWindow = std::make_shared<WBWindow>(
                    file.name,
                    QRect(220, 120, 480, 320)
                );


                dirWindow->setTitle(file.name);
                dirWindow->setContentPath(amigaPath);


                openDirectoryInWindow(dirWindow, amigaPath);


                windowManager.addWindow(dirWindow);
                windowManager.selectAt(position);
                update();
                return;
            }
        }

    }


    if(windowManager.handleDoubleClick(position))
    {
        update();
        checkPendingDirectories();
    }
}



void WBDesktop::checkPendingDirectories()
{
    qDebug() << "Checking for pending directories...";


    for(auto &window : windowManager.getWindows())
    {
        if(window && !window->isClosed() && !window->isMinimized())
        {
            QString pending = window->getPendingDirectory();

            if(!pending.isEmpty())
            {
                qDebug() << "Opening pending directory:" << pending;


                auto dirWindow = std::make_shared<WBWindow>(
                    WBPath::getFileName(pending),
                    QRect(240, 140, 480, 320)
                );

                dirWindow->setTitle(WBPath::getFileName(pending));
                dirWindow->setContentPath(pending);
                openDirectoryInWindow(dirWindow, pending);
                windowManager.addWindow(dirWindow);
                windowManager.selectAt(QPoint());
                window->clearPendingDirectory();
                update();
            }
        }
    }
}



void WBDesktop::openDirectoryInWindow(
    std::shared_ptr<WBWindow> window,
    const QString &amigaPath
)
{
    WBFileManager dirFileManager;

    qDebug() << "Scanning:" << amigaPath;


    auto dirContents = dirFileManager.scanAmigaDirectory(amigaPath, "./assets/icons/");


    qDebug() << "Found" << dirContents.size() << "items in" << amigaPath;


    int x = 10;
    int y = 10;
    const int spacing = 80;
    const int perRow = 5;
    int count = 0;


    for(const auto &dirFile : dirContents)
    {
        WBIcon dirIcon(
            dirFile.name,
            dirFile.iconPath,
            QPoint(x, y),
            dirFile.amigaPath,
            dirFile.isDirectory
        );
        window->addContentIcon(dirIcon);

        x += spacing;
        count++;
        if(count % perRow == 0)
        {
            x = 10;
            y += spacing;
        }
    }
}



void WBDesktop::mouseMoveEvent(
    QMouseEvent *event
)
{
    const QPoint position = event->position().toPoint();
    const QRect dirtyRect = windowManager.handleMouseMove(position);

    if(!dirtyRect.isEmpty())
    {
        update(dirtyRect.adjusted(-8, -8, 8, 8));
    }
}



void WBDesktop::mouseReleaseEvent(
    QMouseEvent *event
)
{
    Q_UNUSED(event);

    windowManager.handleMouseRelease();
    update();
}
