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
class ConsoleTetrisAdapter;
namespace s21 {
class TetrisGame : public QObject {
  friend class ::TetrisGameTest;
  friend class ::ConsoleTetrisAdapter;
  Q_OBJECT
 public:
  ~TetrisGame();
  explicit TetrisGame(QObject *parent = nullptr);
  void newGame();

  struct Tetromino {
    QVector<QVector<int>> shape;
    int size;
    int type;
  };

  static const QColor COLORS[7];
  static const QVector<QVector<QVector<int>>> TETROMINOS;

  const QVector<QVector<int>> &getBoard() const { return m_board; }
  const Tetromino &getCurrentPiece() const { return m_currentPiece; }
  int getCurrentX() const { return m_currentX; }
  int getCurrentY() const { return m_currentY; }
  bool isGameOver() const { return m_gameOverFlag; }
  int getScore() const { return m_score; }
  int getLevel() const { return m_level; }
  const Tetromino &getNextPiece() const { return m_nextPiece; }
  int getHighScore() const { return m_highScore; }
  QTimer *getTimer() const { return timer; }
  bool isPaused() const { return m_pauseFlag; }
  void publicHandleKeyEvent(int key) { handleKeyEvent(key); }
  void callGameLoop() { gameLoop(); }
// Новые геттеры и сеттеры для тестирования
#ifdef QT_NO_KEYWORDS
  int getLinesCleared() const { return m_linesCleared; }
  void setBoardCell(int row, int col, int value) { m_board[row][col] = value; }
  void setCurrentPiece(const Tetromino &piece) { m_currentPiece = piece; }
  void setNextPiece(const Tetromino &piece) { m_nextPiece = piece; }
  void setCurrentPosition(int x, int y) {
    m_currentX = x;
    m_currentY = y;
  }
  void setScore(int newScore) { m_score = newScore; }
  void setLinesCleared(int lines) { m_linesCleared = lines; }
  void setHighScore(int high) { m_highScore = high; }

  void callLockPiece() { lockPiece(); }
  void callClearLines() { clearLines(); }
  void callSpawnPiece() { spawnPiece(); }
  void callWriteScore() { write_score(); }
  int callSetHigh() { return set_high(); }

  void handleKeyEvent(int key);
  void gameLoop();
  bool publicTryMove(const Tetromino &piece, int newX, int newY) {
    return tryMove(piece, newX, newY);
  }
  void publicHardDrop() { hardDrop(); }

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
  bool m_pauseFlag = false;
  QVector<QVector<int>> m_board;
  Tetromino m_currentPiece;
  Tetromino m_nextPiece;
  int m_currentX, m_currentY;
  int m_score;
  int m_level;
  int m_highScore;
  int m_linesCleared;
  bool m_gameOverFlag;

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
  void setgamestatus();
};
}  // namespace s21

#endif  // TETRISGAME_H