#include "./gamehelpwindow.h"
#include <QDebug>
GameHelpWindow::GameHelpWindow(QWidget *parent)
    : QWidget(parent), m_score(0), m_level(1)
{
    setFixedSize(100, 300);
}

void GameHelpWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setPen(QPen(Qt::black, 2));
    painter.drawRect(0, 0, width() - 1, height() - 1);

    painter.setFont(QFont("Arial", 10));

    painter.drawText(10, 30, "Score: " + QString::number(m_score));
    painter.drawText(10, 60, "Level: " + QString::number(m_level));
    painter.drawText(10, 90, "High score: " + QString::number(m_newScorehigh));

    // Добавляем проверки перед отрисовкой следующей фигуры
    if (m_nextPiece.size > 0 && !m_nextPiece.shape.empty())
    {
        painter.drawText(10, 120, "Next:");
        int startX = 20;
        int startY = 140;
        int cellSize = 10;

        for (int y = 0; y < m_nextPiece.size; y++)
        {
            // Проверка выхода за границы вектора
            if (y >= m_nextPiece.shape.size())
                break;

            for (int x = 0; x < m_nextPiece.size; x++)
            {
                // Проверка выхода за границы вектора
                if (x >= m_nextPiece.shape[y].size())
                    break;

                if (m_nextPiece.shape[y][x])
                {
                    QRect rect(startX + x * cellSize, startY + y * cellSize, cellSize, cellSize);
                    // Проверка допустимости индекса цвета
                    if (m_nextPiece.type >= 0 && m_nextPiece.type < 7)
                    {
                        painter.fillRect(rect, TetrisGame::COLORS[m_nextPiece.type]);
                    }
                    painter.setPen(Qt::black);
                    painter.drawRect(rect);
                }
            }
        }
    }
}
void GameHelpWindow::chengetextslotHighScore(int newScorehigh)
{
    m_newScorehigh = newScorehigh;   
          //qDebug() << "Score updated:222" << m_newScorehigh;

    update();
}
void GameHelpWindow::chengetextslotScore(int newScore)
{
    m_score = newScore;
    
    update();// Более эффективно, чем repaint()
}
void GameHelpWindow::updateScore(int newScore)
{
    m_score = newScore;
    update();
}
void GameHelpWindow::updateLevel(int newLevel)
{
    m_level = newLevel;
    update();
}

void GameHelpWindow::updateNextPiece()
{
    if (auto game = qobject_cast<TetrisGame *>(sender()))
    {
        m_nextPiece = game->getNextPiece();
        update();
    }
    update();
}