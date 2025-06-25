#ifndef TETRISGAME_H
#define TETRISGAME_H

#include <QObject>
#include <QTimer>
#include <QVector>
#include <fstream>

const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;
class GameHelpWindow;
class TetrisGameTest;
namespace s21
{
  class TetrisGame : public QObject
  {
    friend class ::TetrisGameTest;
    Q_OBJECT
  public:
    ~TetrisGame();
    explicit TetrisGame(QObject *parent = nullptr);
    void newGame();

    struct Tetromino
    {
      QVector<QVector<int>> shape;
      int size;
      int type;
    };

    static const QColor COLORS[7];
    static const QVector<QVector<QVector<int>>> TETROMINOS;

    const QVector<QVector<int>> &getBoard() const { return board; }
    const Tetromino &getCurrentPiece() const { return currentPiece; }
    int getCurrentX() const { return currentX; }
    int getCurrentY() const { return currentY; }
    bool isGameOver() const { return gameOverFlag; }
    int getScore() const { return score; }
    int getLevel() const { return level; }
    const Tetromino &getNextPiece() const { return nextPiece; }
    int getHighScore() const { return m_highScore; }
// Новые геттеры и сеттеры для тестирования
#ifdef QT_NO_KEYWORDS
    int getLinesCleared() const { return linesCleared; }
    void setBoardCell(int row, int col, int value) { board[row][col] = value; }
    void setCurrentPiece(const Tetromino &piece) { currentPiece = piece; }
    void setNextPiece(const Tetromino &piece) { nextPiece = piece; }
    void setCurrentPosition(int x, int y)
    {
      currentX = x;
      currentY = y;
    }
    void setScore(int newScore) { score = newScore; }
    void setLinesCleared(int lines) { linesCleared = lines; }
    void setHighScore(int high) { m_highScore = high; }
    void callGameLoop() { gameLoop(); }
    void callLockPiece() { lockPiece(); }
    void callClearLines() { clearLines(); }
    void callSpawnPiece() { spawnPiece(); }
    void callWriteScore() { write_score(); }
    int callSetHigh() { return set_high(); }
    void publicHandleKeyEvent(int key)
    {
      handleKeyEvent(key);
    }
    void handleKeyEvent(int key);
    void gameLoop();
    bool publicTryMove(const Tetromino &piece, int newX, int newY)
    {
      return tryMove(piece, newX, newY);
    }
    void publicHardDrop()
    {
      hardDrop();
    }
    QTimer *getTimer() const { return timer; }

#endif
#ifndef QT_NO_KEYWORDS
  public slots:
    void handleKeyEvent(int key);

  signals:
    void needRepaint();
    void scoreChanged(int newScore);
    void highscoreChanged(int newScore);
    void levelChanged(int newLevel);
    void nextPieceChanged();
    void requestGameMenu();

  private slots:
    void gameLoop();
#endif
  private:
    QVector<QVector<int>> board;
    Tetromino currentPiece;
    Tetromino nextPiece;
    int currentX, currentY;
    int score;
    int level;
    int m_highScore;
    int linesCleared;
    bool gameOverFlag;

    QTimer *timer;

    Tetromino getRandomPiece();
    bool tryMove(const Tetromino &piece, int newX, int newY);
    void rotatePiece();
    void hardDrop();
    void lockPiece();
    void spawnPiece();
    void clearLines();
    void gameOver();
    int set_high();
    void write_score();
  };
}

#endif // TETRISGAME_H