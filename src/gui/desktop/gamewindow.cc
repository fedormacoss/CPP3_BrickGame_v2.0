#include "./gamewindow.h"
GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent), m_gameType(0) , m_game(nullptr)
{
    setFixedSize(150, 300);
    setFocusPolicy(Qt::StrongFocus);
    setFocus();
}
void GameWindow::paintEvent(QPaintEvent *event)
{
    Start_Game();

    Q_UNUSED(event);
    QPainter painter;
    painter.begin(this);
    if (!m_game) return; 
    if (m_game->m_isgmaeover)
    {
        painter.drawRect(0, 0, width() - 1, height() - 1);
        painter.setFont(QFont("Arial", 10, 700));
        painter.drawText(QRect(0, 0, width(), height()), Qt::AlignCenter,
                         QString("game  over \nscore %1").arg(m_game->m_score));
        return;
    }
    painter.drawRect(0, 0, width() - 1, height() - 1);
    // paint snake
    for (int i = 0; i < m_game->m_snake->m_snakebody.size(); i++)
    {
        painter.drawEllipse(m_game->m_snake->m_snakebody[i]->m_x * m_ItemSize, m_game->m_snake->m_snakebody[i]->m_y * m_ItemSize, m_ItemSize, m_ItemSize);
    }
    painter.drawEllipse(m_game->m_food->m_x * m_ItemSize, m_game->m_food->m_y * m_ItemSize, m_ItemSize, m_ItemSize);
    painter.end();
}
void GameWindow::Start_Game()
{
    if (m_gameType == 1)
    {
        m_game = new Game;
        m_game->set_width(width());
        m_game->set_height(height());
        m_gameType = 0;
        
        connect(m_game, &Game::needRepaint, this, QOverload<>::of(&GameWindow::repaint));
    }
}

void GameWindow::Set_Game_type(int gameType)
{
    m_gameType = gameType;
        if (m_gameType == 1 && !m_game) {
        m_game = new Game;
        m_game->set_width(width());
        connect(m_game, &Game::needRepaint, this, QOverload<>::of(&GameWindow::repaint));
    }
}
void GameWindow::keyPressEvent(QKeyEvent *event)
{
    if (m_game)
    {
        m_game->handleKeyPress(event); // Перенаправление события в Game
    }
    else
    {

        QWidget::keyPressEvent(event); // Стандартная обработка
    }
}