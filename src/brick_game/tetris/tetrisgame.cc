#include "tetrisgame.h"

#include <QCoreApplication>
#include <QFont>
#include <QMessageBox>
#include <QPainter>
#include <QRandomGenerator>

#include "../../gui/desktop/gamehelpwindow.h"
namespace s21
{
  const QVector<QVector<QVector<int>>> TetrisGame::TETROMINOS = {
      {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
      {{1, 0, 0}, {1, 1, 1}, {0, 0, 0}},
      {{0, 0, 1}, {1, 1, 1}, {0, 0, 0}},
      {{1, 1}, {1, 1}},
      {{0, 1, 1}, {1, 1, 0}, {0, 0, 0}},
      {{0, 1, 0}, {1, 1, 1}, {0, 0, 0}},
      {{1, 1, 0}, {0, 1, 1}, {0, 0, 0}}};

  const QColor TetrisGame::COLORS[] = {QColor(Qt::cyan), QColor(Qt::blue),
                                       QColor(255, 165, 0), QColor(Qt::yellow),
                                       QColor(Qt::green), QColor(128, 0, 128),
                                       QColor(Qt::red)};

  TetrisGame::TetrisGame(QObject *parent)
      : QObject(parent),
        m_board(BOARD_HEIGHT, QVector<int>(BOARD_WIDTH, 0)),
        m_score(0),
        m_level(1),
        m_linesCleared(0),
        m_gameOverFlag(false)
  {
    timer = new QTimer(this); // Используем this как родителя
    connect(timer, &QTimer::timeout, this, &TetrisGame::gameLoop);
  }

  TetrisGame::~TetrisGame() { timer->stop(); }
  void TetrisGame::newGame()
  {
    m_highScore = set_high();
    emit highscoreChanged(m_highScore);
    // Сброс игрового поля
    for (int i = 0; i < BOARD_HEIGHT; ++i)
    {
      m_board[i].fill(0);
    }

    m_score = 0;
    m_level = 1;
    m_linesCleared = 0;
    m_gameOverFlag = false;

    // Генерация новых фигур
    m_currentPiece = getRandomPiece();
    m_nextPiece = getRandomPiece();

    m_currentX = BOARD_WIDTH / 2 - 1;
    m_currentY = 0;

    // Перезапуск таймера
    if (!timer->isActive())
    {
      timer->start(500);
    }
    emit nextPieceChanged();
    emit needRepaint();
  }
  void TetrisGame::setgamestatus()
  {
    if (m_pauseFlag)
    {
      if (timer)
        timer->stop();
    }
    else
    {
      if (timer)
        timer->start(500);
    }
  }
  void TetrisGame::handleKeyEvent(int key)
  {
    if (m_gameOverFlag)
    {
      if (key == Qt::Key_Enter || key == Qt::Key_Return)
      {
        newGame();
      }
      return;
    }
    else if ((key == Qt::Key_Enter || key == Qt::Key_Return))
    {
      emit requestGameMenu();
      return;
    }
    else if ((key == Qt::Key_Escape))
    {
      gameOver();
      return;
    }
    switch (key)
    {
    case Qt::Key_Left:
      tryMove(m_currentPiece, m_currentX - 1, m_currentY);
      emit needRepaint();
      break;
    case Qt::Key_Right:
      tryMove(m_currentPiece, m_currentX + 1, m_currentY);
      emit needRepaint();
      break;
    case Qt::Key_Down:
      tryMove(m_currentPiece, m_currentX, m_currentY + 1);
      emit needRepaint();
      break;
    case Qt::Key_Up:
      rotatePiece();
      emit needRepaint();
      break;
    case Qt::Key_Space:
      hardDrop();
      lockPiece();
      clearLines();
      spawnPiece();
      emit needRepaint();
      break;

    case Qt::Key_P:
      if (m_gameOverFlag)
      {
        newGame();
        return;
      }
      m_pauseFlag = !m_pauseFlag;
      setgamestatus();
      emit needRepaint();
      break;
    }
  }

  void TetrisGame::gameLoop()
  {
    if (!tryMove(m_currentPiece, m_currentX, m_currentY + 1))
    {
      lockPiece();
      clearLines();
      spawnPiece();
    }
    emit needRepaint();
  }

  TetrisGame::Tetromino TetrisGame::getRandomPiece()
  {
    Tetromino piece;
    int type = QRandomGenerator::global()->bounded(7);
    piece.type = type;
    piece.shape = TETROMINOS[type];
    piece.size = piece.shape.size();
    return piece;
  }

  bool TetrisGame::tryMove(const Tetromino &piece, int newX, int newY)
  {
    for (int y = 0; y < piece.size; y++)
    {
      for (int x = 0; x < piece.size; x++)
      {
        if (piece.shape[y][x] == 0)
          continue;

        int boardX = newX + x;
        int boardY = newY + y;

        // Проверка границ
        if (boardX < 0 || boardX >= BOARD_WIDTH || boardY >= BOARD_HEIGHT)
        {
          return false;
        }

        // Проверка столкновений
        if (boardY >= 0 && m_board[boardY][boardX])
        {
          return false;
        }
      }
    }

    m_currentX = newX;
    m_currentY = newY;
    return true;
  }

  void TetrisGame::rotatePiece()
  {
    Tetromino rotated = m_currentPiece;
    int size = rotated.size;

    for (int y = 0; y < size; y++)
    {
      for (int x = 0; x < size; x++)
      {
        rotated.shape[x][size - 1 - y] = m_currentPiece.shape[y][x];
      }
    }

    if (tryMove(rotated, m_currentX, m_currentY))
    {
      m_currentPiece = rotated;
    }
  }

  void TetrisGame::hardDrop()
  {
    while (tryMove(m_currentPiece, m_currentX, m_currentY + 1))
    {
    }
  }

  void TetrisGame::lockPiece()
  {
    for (int y = 0; y < m_currentPiece.size; y++)
    {
      for (int x = 0; x < m_currentPiece.size; x++)
      {
        if (m_currentPiece.shape[y][x])
        {
          int boardX = m_currentX + x;
          int boardY = m_currentY + y;

          if (boardY < 0)
          {
            gameOver();
            return;
          }

          m_board[boardY][boardX] = m_currentPiece.type + 1;
        }
      }
    }
  }

  void TetrisGame::spawnPiece()
  {
    m_currentPiece = m_nextPiece;
    m_nextPiece = getRandomPiece();
    m_currentX = BOARD_WIDTH / 2 - 1;
    m_currentY = 0;

    if (!tryMove(m_currentPiece, m_currentX, m_currentY))
    {
      gameOver();
    }
    emit nextPieceChanged();
    emit needRepaint();
  }

  void TetrisGame::clearLines()
  {
    int linesToClear = 0;

    for (int y = BOARD_HEIGHT - 1; y >= 0; y--)
    {
      bool lineComplete = true;
      for (int x = 0; x < BOARD_WIDTH; x++)
      {
        if (m_board[y][x] == 0)
        {
          lineComplete = false;
          break;
        }
      }

      if (lineComplete)
      {
        linesToClear++;

        for (int yy = y; yy > 0; yy--)
        {
          for (int x = 0; x < BOARD_WIDTH; x++)
          {
            m_board[yy][x] = m_board[yy - 1][x];
          }
        }
        for (int x = 0; x < BOARD_WIDTH; x++)
        {
          m_board[0][x] = 0;
        }
        y++;
      }
    }

    if (linesToClear > 0)
    {
      // Обновление счета
      m_linesCleared += linesToClear;
      m_score += (linesToClear * linesToClear * 100) * m_level;
      m_level = m_linesCleared / 10 + 1;

      // Ускорение игры
      int newInterval = 500 - (m_level - 1) * 40;
      if (newInterval < 100)
        newInterval = 100;
      timer->setInterval(newInterval);
      if (set_high() < m_score)
      {
        write_score();
        m_highScore = set_high();
        emit highscoreChanged(m_highScore);
      }
      emit scoreChanged(m_score);
      emit levelChanged(m_level);
    }
  }

  void TetrisGame::gameOver()
  {
    write_score();
    m_gameOverFlag = true;
    timer->stop();
    emit needRepaint();
  }
  int TetrisGame::set_high()
  {
    int hig = 0;
    std::ifstream inFile("score_tetris.txt");
    if (inFile)
    {
      inFile >> hig;
      if (inFile.fail())
        hig = 0;
    }
    return hig;
  }
  void TetrisGame::write_score()
  {
    std::ifstream inFile("score_tetris.txt");
    if (inFile)
    {
      if (!(inFile >> m_highScore))
      {
        m_highScore = 0;
      }
      inFile.close();
    }

    if (m_score > m_highScore)
    {
      std::ofstream outFile("score_tetris.txt");
      if (outFile)
      {
        outFile << this->m_score;
      }
    }
  }
}