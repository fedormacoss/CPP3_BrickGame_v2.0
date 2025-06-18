#include"./gamehelpwindow.h"
GameHelpWindow::GameHelpWindow(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(100, 300);
    setFocusPolicy(Qt::StrongFocus); 
}
void GameHelpWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(0, 0, width()-1, height()-1);
    


   
}