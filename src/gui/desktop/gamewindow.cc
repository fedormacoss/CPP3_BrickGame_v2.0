#include "./gamewindow.h"

GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent), m_game(nullptr), m_gameType(0), m_tetrisGame(nullptr)
{
    setFixedSize(150, 300);
    setFocusPolicy(Qt::StrongFocus);
}
GameWindow::~GameWindow()

{
    if (m_game)
    {
        m_game->stopGame();
        delete m_game;
        m_game = nullptr;
    }

}
void GameWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    if (m_gameType == 1 && m_game)
    {
        if (!m_game->m_food)
            return;
        if (!m_game)
            return;

        QPainter painter(this);
        // painter.begin(this);

        if (m_game->m_isgmaeover)
        {
            painter.drawRect(0, 0, width() - 1, height() - 1);
            painter.setFont(QFont("Arial", 10, 700));
            painter.drawText(rect(), Qt::AlignCenter,
                             QString("Game Over\nScore: %1").arg(m_game->m_score));
            return;
        }

        painter.drawRect(0, 0, width() - 1, height() - 1);

        // Отрисовка змейки
        for (SnakeItem *item : m_game->m_snake->m_snakebody)
        {
            painter.drawEllipse(
                item->m_x * m_ItemSize,
                item->m_y * m_ItemSize,
                m_ItemSize,
                m_ItemSize);
        }

        // Отрисовка еды
        painter.drawEllipse(
            m_game->m_food->m_x * m_ItemSize,
            m_game->m_food->m_y * m_ItemSize,
            m_ItemSize,
            m_ItemSize);
        painter.end();
    }
    else if (m_gameType == 2 && m_tetrisGame)
    {
        QPainter painter(this);

        // Отрисовка игрового поля
        for (int y = 0; y < BOARD_HEIGHT; y++)
        {
            for (int x = 0; x < BOARD_WIDTH; x++)
            {
                int cell = m_tetrisGame->getBoard()[y][x];
                QRect rect(x * m_cellSize, y * m_cellSize, m_cellSize, m_cellSize);
                if (cell)
                {
                    painter.fillRect(rect, TetrisGame::COLORS[cell - 1]);
                }
                else
                {
                    painter.fillRect(rect, Qt::lightGray);
                }
                painter.setPen(Qt::black);
                painter.drawRect(rect);
            }
        }

        // Отрисовка текущей фигуры
        if (!m_tetrisGame->isGameOver())
        {
            TetrisGame::Tetromino piece = m_tetrisGame->getCurrentPiece();
            int curX = m_tetrisGame->getCurrentX();
            int curY = m_tetrisGame->getCurrentY();
            for (int y = 0; y < piece.size; y++)
            {
                for (int x = 0; x < piece.size; x++)
                {
                    if (piece.shape[y][x])
                    {
                        QRect rect((curX + x) * m_cellSize, (curY + y) * m_cellSize, m_cellSize, m_cellSize);
                        painter.fillRect(rect, TetrisGame::COLORS[piece.type]);
                        painter.setPen(Qt::black);
                        painter.drawRect(rect);
                    }
                }
            }
        }

        if (m_tetrisGame->isGameOver())
        {
            painter.setPen(Qt::red);
            painter.setFont(QFont("Arial", 20, QFont::Bold));
            painter.drawText(rect(), Qt::AlignCenter, "GAME OVER");
        }
    }
}

void GameWindow::Set_Game_type(int gameType)
{
    m_gameType = gameType;
    if (m_gameType == 1 && !m_game)
    {
        m_game = new Game(this);
        m_game->set_width(width());
        m_game->set_height(height());

        // Подключение сигналов
       connect(m_game, &Game::needRepaint, this, QOverload<>::of(&GameWindow::repaint));

        // Запуск игры
        m_game->startnewgame();
    }
    else if (m_gameType == 2)
    {
        m_cellSize = height() / BOARD_HEIGHT;
        if (m_tetrisGame)
        {
            connect(m_tetrisGame, &TetrisGame::needRepaint, this, QOverload<>::of(&GameWindow::repaint));
        }
    }
}

void GameWindow::keyPressEvent(QKeyEvent *event)
{
    if (m_game && m_gameType == 1)
    {
        m_game->handleKeyPress(event);
    }
    else if (m_gameType == 2 && m_tetrisGame)
    {
        m_tetrisGame->handleKeyEvent(event->key());
    }
    else
    {
        QWidget::keyPressEvent(event);
    }
}
