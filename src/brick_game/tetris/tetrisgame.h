#ifndef TETRISGAME_H
#define TETRISGAME_H

#include <QObject>
#include <QTimer>
#include <QVector>

const int BOARD_WIDTH = 10;
const int BOARD_HEIGHT = 20;
class GameHelpWindow;

class TetrisGame : public QObject
{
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

    // Геттеры для доступа к данным
    const QVector<QVector<int>>& getBoard() const { return board; }
    const Tetromino& getCurrentPiece() const { return currentPiece; }
    int getCurrentX() const { return currentX; }
    int getCurrentY() const { return currentY; }
    bool isGameOver() const { return gameOverFlag; }
    int getScore() const { return score; }
    int getLevel() const { return level; }
    const Tetromino& getNextPiece() const { return nextPiece; }

public slots:
    void handleKeyEvent(int key);

signals:
    void needRepaint();
    void scoreChanged(int newScore);
    void levelChanged(int newLevel);
    void nextPieceChanged();

private slots:
    void gameLoop();

private:
    QVector<QVector<int>> board;
    Tetromino currentPiece;
    Tetromino nextPiece;
    int currentX, currentY;
    int score;
    int level;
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
};

#endif // TETRISGAME_H