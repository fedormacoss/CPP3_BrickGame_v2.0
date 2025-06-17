#include"./gamewindow.h"
GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(250, 300);
    setFocusPolicy(Qt::StrongFocus); 
}
void GameWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(0, 0, width()-1, height()-1);
    
}