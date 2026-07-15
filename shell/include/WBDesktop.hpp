#ifndef WBDESKTOP_HPP
#define WBDESKTOP_HPP

#include <QWidget>
#include <QPainter>

class WBDesktop : public QWidget
{
    Q_OBJECT

public:
    explicit WBDesktop(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif
