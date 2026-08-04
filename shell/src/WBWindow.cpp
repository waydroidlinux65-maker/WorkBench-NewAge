#include "WBWindow.hpp"
#include "WBIcon.hpp"
#include "WBTheme.hpp"

#include <QFont>
#include <QPen>
#include <QRect>
#include <algorithm>


WBWindow::WBWindow(
    const QString &title,
    const QRect &geometry
)
    : windowTitle(title),
      windowGeometry(geometry)
{
}



void WBWindow::draw(
    QPainter &painter
) const
{
    if(closed || minimized)
    {
        return;
    }

    const int frameInset = 4;
    const int titleHeight = 24;
    const QColor titleColor = active ? WBTheme::windowActiveTitle() : WBTheme::windowInactiveTitle();

    const QRect frameRect(windowGeometry.x(), windowGeometry.y(), windowGeometry.width(), windowGeometry.height());
    const QRect titleBarRect(windowGeometry.x() + 1, windowGeometry.y() + 1, windowGeometry.width() - 2, titleHeight);
    const QRect contentRect(windowGeometry.x() + frameInset, windowGeometry.y() + titleHeight + frameInset,
                          windowGeometry.width() - (frameInset * 2), windowGeometry.height() - titleHeight - (frameInset * 2));

    painter.save();
    painter.fillRect(QRect(windowGeometry.x() + 6, windowGeometry.y() + 6, windowGeometry.width(), windowGeometry.height()), QColor(0, 0, 0, 70));
    painter.fillRect(frameRect, WBTheme::windowFace());
    painter.setPen(QPen(WBTheme::windowShadow(), 2));
    painter.drawRect(frameRect);
    painter.setPen(QPen(WBTheme::border(), 1));
    painter.drawLine(windowGeometry.x() + 2, windowGeometry.y() + titleHeight + 2, windowGeometry.x() + windowGeometry.width() - 3, windowGeometry.y() + titleHeight + 2);
    painter.fillRect(titleBarRect, titleColor);
    painter.setPen(QPen(WBTheme::windowInset(), 1));
    painter.drawLine(titleBarRect.x(), titleBarRect.y() + titleBarRect.height() - 1, titleBarRect.x() + titleBarRect.width(), titleBarRect.y() + titleBarRect.height() - 1);
    painter.setPen(QPen(WBTheme::windowInset(), 1));
    painter.drawRect(titleBarRect);
    painter.setPen(WBTheme::text());
    QFont font("Sans");
    font.setPointSize(9);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(QRect(titleBarRect.x() + 40, titleBarRect.y(), titleBarRect.width() - 72, titleBarRect.height()), Qt::AlignLeft | Qt::AlignVCenter, windowTitle);
    painter.setPen(QPen(WBTheme::border(), 1));
    painter.drawRect(contentRect);
    painter.fillRect(contentRect, WBTheme::windowInset());
    painter.setPen(QPen(WBTheme::border(), 1));
    painter.drawRect(QRect(titleBarRect.x() + 8, titleBarRect.y() + 6, 12, 12));
    painter.drawRect(QRect(titleBarRect.x() + 24, titleBarRect.y() + 6, 12, 12));
    painter.drawRect(QRect(titleBarRect.x() + titleBarRect.width() - 24, titleBarRect.y() + 6, 12, 12));

    const QRect scrollbarRect(contentRect.x() + contentRect.width() - 16, contentRect.y() + 8, 12, contentRect.height() - 16);
    painter.drawRect(scrollbarRect);
    const int thumbHeight = std::max(24, scrollbarRect.height() / 4);
    const int maxTravel = std::max(0, scrollbarRect.height() - thumbHeight - 4);
    const int clampedScroll = std::clamp(scrollPosition, 0, maxTravel);
    const int thumbY = scrollbarRect.y() + 2 + clampedScroll;
    painter.fillRect(QRect(scrollbarRect.x() + 2, thumbY, 8, thumbHeight), QColor("#C0C0C0"));

    if(prefsIconVisible)
    {
        const QRect prefsTile(contentRect.x() + 28, contentRect.y() + 24, 56, 44);
        painter.setPen(WBTheme::border());
        painter.setFont(QFont("Sans", 8));
        painter.fillRect(prefsTile, QColor("#E0E0E0"));
        painter.drawRect(prefsTile);
        painter.drawRect(QRect(prefsTile.x() + 10, prefsTile.y() + 8, 16, 16));
        painter.drawRect(QRect(prefsTile.x() + 34, prefsTile.y() + 8, 16, 16));
        painter.drawRect(QRect(prefsTile.x() + 20, prefsTile.y() + 22, 16, 16));
        painter.drawText(QRect(prefsTile.x(), prefsTile.y() + 30, prefsTile.width(), 16), Qt::AlignCenter, "Prefs");
    }

    if(!contentIconsList.empty())
    {
        painter.save();
        painter.translate(windowGeometry.x(), windowGeometry.y());
        for(const auto &icon : contentIconsList)
        {
            QPoint iconPos = icon.position();
            iconPos += QPoint(10, 40);
            painter.save();
            painter.translate(iconPos.x(), iconPos.y());
            icon.draw(painter);
            painter.restore();
        }
        painter.restore();
    }

    painter.restore();
}


bool WBWindow::contains(const QPoint &position) const { return windowGeometry.contains(position); }


WBWindow::HitTestResult WBWindow::hitTest(const QPoint &position) const
{
    const int titleHeight = 24;
    const QRect titleBarRect(windowGeometry.x() + 1, windowGeometry.y() + 1, windowGeometry.width() - 2, titleHeight);
    const QRect closeButtonRect(titleBarRect.x() + 8, titleBarRect.y() + 6, 12, 12);
    const QRect minimizeButtonRect(titleBarRect.x() + 24, titleBarRect.y() + 6, 12, 12);
    const QRect scrollbarRect(windowGeometry.x() + windowGeometry.width() - 20, windowGeometry.y() + 32, 12, windowGeometry.height() - 40);
    if(closeButtonRect.contains(position)) return HitTestResult::CloseButton;
    if(minimizeButtonRect.contains(position)) return HitTestResult::MinimizeButton;
    if(scrollbarRect.contains(position)) return HitTestResult::ScrollBar;
    if(titleBarRect.contains(position)) return HitTestResult::TitleBar;
    if(contains(position))
    {
        for(size_t i = 0; i < contentIconsList.size(); ++i)
        {
            const auto &icon = contentIconsList[i];
            QPoint windowRelativePos = position - windowGeometry.topLeft();
            QPoint iconRelativePos = windowRelativePos - icon.position() - QPoint(10, 40);
            if(icon.contains(iconRelativePos))
            {
                lastContentIconIndex = static_cast<int>(i);
                return HitTestResult::ContentIcon;
            }
        }
        return HitTestResult::Content;
    }
    return HitTestResult::None;
}


bool WBWindow::handleMousePress(const QPoint &position)
{
    if(closed || minimized) return false;
    const HitTestResult hit = hitTest(position);
    if(hit == HitTestResult::CloseButton) { closed = true; return true; }
    if(hit == HitTestResult::MinimizeButton) { minimized = !minimized; return true; }
    if(hit == HitTestResult::TitleBar) { dragging = true; dragStart = position; dragOrigin = windowGeometry.topLeft(); return true; }
    if(hit == HitTestResult::ScrollBar)
    {
        const int trackHeight = std::max(0, windowGeometry.height() - 80);
        const int thumbHeight = std::max(24, trackHeight / 4);
        const int maxTravel = std::max(0, trackHeight - thumbHeight - 4);
        scrollPosition = std::clamp(position.y() - windowGeometry.y() - 32, 0, maxTravel);
        return true;
    }
    return false;
}


bool WBWindow::handleDoubleClick(const QPoint &position)
{
    if(!prefsIconVisible)
    {
        const QRect prefsTile(windowGeometry.x() + 20, windowGeometry.y() + 24 + 24, 56, 44);
        if(prefsTile.contains(position)) { prefsIconVisible = false; return true; }
    }
    const HitTestResult hit = hitTest(position);
    if(hit == HitTestResult::ContentIcon)
    {
        if(lastContentIconIndex >= 0 && lastContentIconIndex < (int)contentIconsList.size())
        {
            const WBIcon &icon = contentIconsList[lastContentIconIndex];
            if(icon.isDirectory()) { pendingDirectory = icon.amigaPath(); return true; }
        }
    }
    return false;
}


void WBWindow::handleMouseMove(const QPoint &position)
{
    if(!dragging) return;
    const QPoint delta = position - dragStart;
    const QRect oldGeometry = windowGeometry;
    windowGeometry.moveTo(dragOrigin + delta);
    previousGeometryValue = oldGeometry;
}


bool WBWindow::isDragging() const { return dragging; }
QRect WBWindow::previousGeometry() const { return previousGeometryValue; }
void WBWindow::handleMouseRelease() { dragging = false; }
void WBWindow::setTitle(const QString &title) { windowTitle = title; }
void WBWindow::setGeometry(const QRect &geometry) { windowGeometry = geometry; }
void WBWindow::setActive(bool activeState) { active = activeState; }
QString WBWindow::title() const { return windowTitle; }
QRect WBWindow::geometry() const { return windowGeometry; }
bool WBWindow::isActive() const { return active; }
bool WBWindow::isClosed() const { return closed; }
bool WBWindow::isMinimized() const { return minimized; }
bool WBWindow::hasPrefsIcon() const { return prefsIconVisible; }
void WBWindow::setContentPath(const QString &path) { contentPathValue = path; isDirWindow = true; }
QString WBWindow::contentPath() const { return contentPathValue; }
void WBWindow::addContentIcon(const WBIcon &icon) { contentIconsList.push_back(icon); }
void WBWindow::clearContentIcons() { contentIconsList.clear(); }
const std::vector<WBIcon> &WBWindow::contentIcons() const { return contentIconsList; }
bool WBWindow::isDirectoryWindow() const { return isDirWindow; }
QString WBWindow::getPendingDirectory() const { return pendingDirectory; }
void WBWindow::clearPendingDirectory() { pendingDirectory.clear(); }
