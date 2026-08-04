#ifndef WBWINDOW_HPP
#define WBWINDOW_HPP

#include <QObject>
#include <QPainter>
#include <QPoint>
#include <QRect>
#include <QString>
#include <vector>

class WBIcon;

class WBWindow : public QObject
{

    Q_OBJECT

public:

    enum class HitTestResult
    {
        None,
        TitleBar,
        CloseButton,
        MinimizeButton,
        ScrollBar,
        Content,
        ContentIcon
    };


    explicit WBWindow(
        const QString &title = "Untitled",
        const QRect &geometry = QRect(160, 120, 420, 260)
    );


    void draw(
        QPainter &painter
    ) const;


    bool contains(
        const QPoint &position
    ) const;


    HitTestResult hitTest(
        const QPoint &position
    ) const;


    bool handleMousePress(
        const QPoint &position
    );


    bool handleDoubleClick(
        const QPoint &position
    );


    void handleMouseMove(
        const QPoint &position
    );


    bool isDragging() const;


    QRect previousGeometry() const;


    void handleMouseRelease();


    void setTitle(
        const QString &title
    );


    void setGeometry(
        const QRect &geometry
    );


    void setActive(
        bool active
    );


    QString title() const;


    QRect geometry() const;


    bool isActive() const;


    bool isClosed() const;


    bool isMinimized() const;


    bool hasPrefsIcon() const;


    void setContentPath(
        const QString &path
    );


    QString contentPath() const;


    void addContentIcon(
        const WBIcon &icon
    );


    void clearContentIcons();


    const std::vector<WBIcon> &contentIcons() const;


    bool isDirectoryWindow() const;


    QString getPendingDirectory() const;


    void clearPendingDirectory();


private:

    QString windowTitle;

    QRect windowGeometry;

    bool active = false;
    bool minimized = false;
    bool closed = false;
    bool dragging = false;
    QPoint dragStart;
    QPoint dragOrigin;
    int scrollPosition = 0;
    QRect previousGeometryValue;
    bool prefsIconVisible = true;

    QString contentPathValue;
    std::vector<WBIcon> contentIconsList;
    bool isDirWindow = false;
    mutable int lastContentIconIndex = -1;
    mutable QString pendingDirectory;

};


#endif
