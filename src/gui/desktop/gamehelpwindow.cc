#include "./gamehelpwindow.h"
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
    painter.drawRect(0, 0, width() - 1, height() - 1);
    painter.setFont(QFont("Arial", 10, 700));
    painter.drawText(QRect(0, 0, width(), height()), Qt::AlignTop,
                     QString("score %1").arg(m_text));
    painter.drawText(QRect(0, 10, width(), height()), Qt::AlignTop,
                     QString("level %1").arg(1));
}
void GameHelpWindow::chengetextslotScore(QString text)
{
    m_text = text;
    repaint();
}