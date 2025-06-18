#include "./gamehelpwindow.h"

GameHelpWindow::GameHelpWindow(QWidget *parent)
    : QWidget(parent), m_text("Score: 0")
{
    setFixedSize(100, 300);
}

void GameHelpWindow::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(0, 0, width() - 1, height() - 1);
    
    painter.setFont(QFont("Arial", 10));
    
    // Отрисовка счёта
    painter.drawText(QRect(10, 10, width() - 20, 30), Qt::AlignLeft, m_text);
    
    // Отрисовка уровня
    painter.drawText(QRect(10, 50, width() - 20, 30), Qt::AlignLeft, "Level: 1");
}

void GameHelpWindow::chengetextslotScore(QString text) {
    m_text = text;
    update(); // Более эффективно, чем repaint()
}