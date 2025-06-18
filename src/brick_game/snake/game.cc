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
    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;
    m_ispause = false;
    m_isgmaeover = false;
    m_ismoweblok = false;
    m_snake = new Snake();
    m_food = new SnakeItem(10, 10);

    m_movesnaketimer = new QTimer();
    connect(m_movesnaketimer, &QTimer::timeout, this, &Game::movesnakeslot);
    m_movesnaketimer->start(100);

    m_score = 0;
}

Game::Game()
{

    m_snakeitemsize = 10;
    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;
    startnewgame();
}
void Game::set_width(int widht)
{
    m_widht = widht;
}
void Game::set_height(int height)
{
    m_height = height;
}
void Game::handleKeyPress(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space)
    {
        if (m_isgmaeover)
        {
            startnewgame();
            return;
        }
        m_ispause = !m_ispause;
        setgamestatus();
    }

    if (m_ispause || m_isgmaeover)
        return;

    if (event->key() == Qt::Key_Left && m_snake->m_snakedirection != Snake::snakedirection::right)
    {
        m_snake->m_snakedirection = Snake::snakedirection::left;
    }
    else if (event->key() == Qt::Key_Up && m_snake->m_snakedirection != Snake::snakedirection::down)
    {
        m_snake->m_snakedirection = Snake::snakedirection::up;
    }
    else if (event->key() == Qt::Key_Right && m_snake->m_snakedirection != Snake::snakedirection::left)
    {
        m_snake->m_snakedirection = Snake::snakedirection::right;
    }
    else if (event->key() == Qt::Key_Down && m_snake->m_snakedirection != Snake::snakedirection::up)
    {
        m_snake->m_snakedirection = Snake::snakedirection::down;
    }

    emit needRepaint();
}
void Game::setgamestatus()
{
    // QString text;

    if (m_ispause)
    {
        m_movesnaketimer->stop();
        //   text="score: "+QString::number(m_score)+"\ncont-prob";
    }
    else
    {
        m_movesnaketimer->start(100);
        //   text="score: "+QString::number(m_score)+"\npause-prob";
    }
    // emit chengetextsignals(text);
}
void Game::movesnakeslot()
{
    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;
    SnakeItem *newsnakeitem;
    if (m_snake->m_snakedirection == Snake::snakedirection::right)
    {
        newsnakeitem = new SnakeItem(m_snake->m_snakebody[0]->m_x + 1, m_snake->m_snakebody[0]->m_y);
    }
    else if (m_snake->m_snakedirection == Snake::snakedirection::left)
    {
        newsnakeitem = new SnakeItem(m_snake->m_snakebody[0]->m_x - 1, m_snake->m_snakebody[0]->m_y);
    }
    else if (m_snake->m_snakedirection == Snake::snakedirection::up)
    {
        newsnakeitem = new SnakeItem(m_snake->m_snakebody[0]->m_x, m_snake->m_snakebody[0]->m_y - 1);
    }
    else
    {
        newsnakeitem = new SnakeItem(m_snake->m_snakebody[0]->m_x, m_snake->m_snakebody[0]->m_y + 1);
    }
    // colision
    if (newsnakeitem->m_x == m_fillsize_x)
    {
        newsnakeitem->m_x = 0;
    }
    else if (newsnakeitem->m_x < 0)
    {
        newsnakeitem->m_x = m_fillsize_x - 1;
    }
    else if (newsnakeitem->m_y < 0)
    {
        newsnakeitem->m_y = m_fillsize_y - 1;
    }
    else if (newsnakeitem->m_y == m_fillsize_y)
    {
        newsnakeitem->m_y = 0;
    }

    if (m_snake->m_snakebody[0]->m_x == m_food->m_x && m_snake->m_snakebody[0]->m_y == m_food->m_y)
    {
        m_score++;
        createfood();
        //  QString text="score: "+QString::number(m_score)+"\npause-prob";

        // emit chengetextsignals(text);
    }
    else
    {
        m_snake->m_snakebody.removeLast();
    }

    for (int i = 0; i < m_snake->m_snakebody.size(); i++)
    {
        if (newsnakeitem->m_x == m_snake->m_snakebody[i]->m_x && newsnakeitem->m_y == m_snake->m_snakebody[i]->m_y)
        {
            gameover();
            break;
        }
    }
    if (!m_isgmaeover)
    {
        m_snake->m_snakebody.insert(0, newsnakeitem);
    }
    emit needRepaint();
}
void Game::createfood()
{
    m_food->m_x = QRandomGenerator::global()->bounded(0, m_fillsize_x - 1);
    m_food->m_y = QRandomGenerator::global()->bounded(0, m_fillsize_y - 1);
    for (int i = 0; i < m_snake->m_snakebody.size(); i++)
    {
        if (m_food->m_x == m_snake->m_snakebody[i]->m_x && m_food->m_y == m_snake->m_snakebody[i]->m_y)
        {
            return createfood();
        }
    }
}
void Game::gameover()
{
    m_isgmaeover = true;
    m_movesnaketimer->stop();
    // QString text="game ov prob";
    // emit chengetextsignals(text);
    delete m_snake;
    delete m_movesnaketimer;
    delete m_food;
    repaint();
}