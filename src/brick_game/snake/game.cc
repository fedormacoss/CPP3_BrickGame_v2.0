#include "./game.h"

SnakeItem::SnakeItem(int x, int y)
{
    m_x = x;
    m_y = y;
}

Snake::Snake()
{
    m_snakebeginesize = 4;
    for (int i = 0; i < m_snakebeginesize; i++)
    {
        m_snakebody.insert(0, new SnakeItem(i, 0));
    }
    m_snakedirection = snakedirection::right;
}

void Game::startnewgame()
{

    m_ispause = false;
    m_isgmaeover = false;
    m_ismoweblok = false;
    m_snake = new Snake();
    m_food = new SnakeItem(10, 10);

    m_movesnaketimer = new QTimer();
    m_movesnaketimer->start(100);

    m_score = 0;
}

Game::Game()
{

    m_snakeitemsize = 10;
   // m_fillsize = width() / m_snakeitemsize;
    startnewgame();
}