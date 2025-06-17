#include "initwindow.h"
#include <QKeyEvent>

InitWindow::InitWindow(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(300, 300);
    setFocusPolicy(Qt::StrongFocus); 
}

void InitWindow::keyPressEvent(QKeyEvent *event)
{
    UserAction_t action = handleInput(event->key());
    switch(action) {
        case Up:
            m_selectedGame = 1;  // Змейка    
            update();
            
            break;
            
        case Down:
            m_selectedGame = 2;  // Тетрис
            update();
            break;
            
        case Start:  // Enter
            if(m_selectedGame != 0) {
                
                emit gameSelected(m_selectedGame);
            }
            break;
            
        case Terminate:  // Escape
       
            emit gameSelected(-1);  
            break;
            
        default:
            QWidget::keyPressEvent(event);
    }
}

void InitWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(0, 0, width()-1, height()-1);
    
    // Настраиваем шрифт
    painter.setFont(QFont("Arial", 12, QFont::Bold));
    
    // Определяем цвет текста в зависимости от выбора
    QColor snakeColor = (m_selectedGame == 1) ? Qt::red : Qt::black;
    QColor tetrisColor = (m_selectedGame == 2) ? Qt::red : Qt::black;
    
    // Рисуем текст с выделением
    painter.setPen(snakeColor);
    painter.drawText(QRect(0, 50, width(), 40), Qt::AlignCenter, "Змейка: ВВЕРХ");
    
    painter.setPen(tetrisColor);
    painter.drawText(QRect(0, 100, width(), 40), Qt::AlignCenter, "Тетрис: ВНИЗ");
    
    // Инструкции
    painter.setPen(Qt::darkBlue);
    painter.drawText(QRect(0, 160, width(), 30), Qt::AlignCenter, "ENTER - начать игру");
    painter.drawText(QRect(0, 190, width(), 30), Qt::AlignCenter, "ESC - выход");
    
    // Отображаем текущий выбор
    if(m_selectedGame != 0) {
        QString gameName = (m_selectedGame == 1) ? "ЗМЕЙКА" : "ТЕТРИС";
        painter.setPen(Qt::blue);
        painter.drawText(QRect(0, 240, width(), 30), Qt::AlignCenter, "Выбрано: " + gameName);
    }
}