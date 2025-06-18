#include "./gamewindow.h"

GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent), m_game(nullptr), m_gameType(0)
{
    setFixedSize(150, 300);
    setFocusPolicy(Qt::StrongFocus);
}

void GameWindow::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    
    if (!m_game) return;
    
    QPainter painter(this);
    painter.begin(this);
    
    if (m_game->m_isgmaeover) {
        painter.drawRect(0, 0, width() - 1, height() - 1);
        painter.setFont(QFont("Arial", 10, 700));
        painter.drawText(rect(), Qt::AlignCenter,
                         QString("Game Over\nScore: %1").arg(m_game->m_score));
        return;
    }
    
    painter.drawRect(0, 0, width() - 1, height() - 1);
    
    // Отрисовка змейки
    for (SnakeItem* item : m_game->m_snake->m_snakebody) {
        painter.drawEllipse(
            item->m_x * m_ItemSize, 
            item->m_y * m_ItemSize, 
            m_ItemSize, 
            m_ItemSize
        );
    }
    
    // Отрисовка еды
    painter.drawEllipse(
        m_game->m_food->m_x * m_ItemSize, 
        m_game->m_food->m_y * m_ItemSize, 
        m_ItemSize, 
        m_ItemSize
    );
    
    painter.end();
}

void GameWindow::Set_Game_type(int gameType) {
    m_gameType = gameType;
    if (m_gameType == 1 && !m_game) {
        m_game = new Game();
        m_game->set_width(width());
        m_game->set_height(height());
        
        // Подключение сигналов
        connect(m_game, &Game::needRepaint, this, QOverload<>::of(&GameWindow::repaint));
        
        // Запуск игры
        m_game->startnewgame();
    }
}

void GameWindow::keyPressEvent(QKeyEvent *event) {
    if (m_game) {
        m_game->handleKeyPress(event);
    } else {
        QWidget::keyPressEvent(event);
    }
}

