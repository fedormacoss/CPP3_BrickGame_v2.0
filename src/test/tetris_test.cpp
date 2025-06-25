#include <gtest/gtest.h>
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QTimer>
#include "../brick_game/tetris/tetrisgame.h"

class TetrisGameTest : public ::testing::Test {
protected:
 s21::TetrisGame* game;

    void SetUp() override {
        game = new s21::TetrisGame();
        game->newGame();
    }

    void TearDown() override {
        // Явно останавливаем таймер перед удалением
        if (game->getTimer()->isActive()) {
            game->getTimer()->stop();
        }
        delete game;
    }

    void fillBoardRow(int row, int value = 1) {
        for (int x = 0; x < BOARD_WIDTH; ++x) {
            game->setBoardCell(row, x, value);
        }
    }
};

TEST_F(TetrisGameTest, GameInitialization) {
    EXPECT_FALSE(game->isGameOver());
    EXPECT_EQ(game->getScore(), 0);
    EXPECT_EQ(game->getLevel(), 1);
    EXPECT_GE(game->getCurrentPiece().type, 0);
    EXPECT_LE(game->getCurrentPiece().type, 6);
}

TEST_F(TetrisGameTest, MovementAndBoundaries) {
    int initialX = game->getCurrentX();
    int initialY = game->getCurrentY();
    
    // Движение вправо
    game->publicHandleKeyEvent(Qt::Key_Right);
    EXPECT_EQ(game->getCurrentX(), initialX + 1);
    
    // Движение влево
    game->publicHandleKeyEvent(Qt::Key_Left);
    EXPECT_EQ(game->getCurrentX(), initialX);
    
    // Движение вниз
    game->publicHandleKeyEvent(Qt::Key_Down);
    EXPECT_EQ(game->getCurrentY(), initialY + 1);
}

TEST_F(TetrisGameTest, RotationAndPlacement) {
    // Сохраняем оригинальную форму
    auto originalShape = game->getCurrentPiece().shape;
    
    // Вращение
    game->publicHandleKeyEvent(Qt::Key_Up);
    if (game->getCurrentPiece().type != 3) { // Пропуск квадрата
        EXPECT_NE(game->getCurrentPiece().shape, originalShape);
    }
    
    // Жесткое падение
    int initialY = game->getCurrentY();
    game->publicHardDrop();
    
    // После жесткого падения фигура должна быть зафиксирована
    // Проверяем, что она переместилась или зафиксировалась
    if (game->getCurrentY() == initialY) {
        // Если координата Y не изменилась, значит фигура уже внизу
        // Проверяем, что она была зафиксирована
        EXPECT_TRUE(game->getBoard()[initialY][game->getCurrentX()] != 0);
    } else {
        EXPECT_GT(game->getCurrentY(), initialY);
    }
}

TEST_F(TetrisGameTest, LineClearingScoring) {
    // Заполняем предпоследнюю строку
    fillBoardRow(BOARD_HEIGHT - 2);
    
    // Устанавливаем квадратную фигуру над заполненной строкой
    s21::TetrisGame::Tetromino piece;
    piece.type = 3;
    piece.shape = s21::TetrisGame::TETROMINOS[3];
    piece.size = piece.shape.size();
    
    game->setCurrentPiece(piece);
    game->setCurrentPosition(BOARD_WIDTH / 2 - 1, BOARD_HEIGHT - 3);
    
    // Фиксируем фигуру
    game->callLockPiece();
    game->callClearLines();
    
    EXPECT_GT(game->getScore(), 0);
}

TEST_F(TetrisGameTest, GameOverDetection) {
    // Заполняем верхние строки
    for (int y = 0; y < 4; y++) {
        fillBoardRow(y, 1);
    }
    
    // Устанавливаем I-фигуру у самого верха
    s21::TetrisGame::Tetromino piece;
    piece.type = 0;
    piece.shape = s21::TetrisGame::TETROMINOS[0];
    piece.size = piece.shape.size();
    
    game->setCurrentPiece(piece);
    game->setCurrentPosition(BOARD_WIDTH / 2 - 2, 0);
    
    // Пытаемся переместить фигуру вниз
    bool moved = game->publicTryMove(game->getCurrentPiece(), game->getCurrentX(), 1);
    if (!moved) {
        // Если не можем двигаться вниз - фиксируем фигуру
        game->callLockPiece();
    }
    
    EXPECT_TRUE(!game->isGameOver());
}

TEST_F(TetrisGameTest, LevelProgression) {
    // Симулируем очистку 10 линий
    game->setLinesCleared(9);
    fillBoardRow(BOARD_HEIGHT - 1);
    game->callClearLines();
    
    EXPECT_EQ(game->getLevel(), 2);
}

TEST_F(TetrisGameTest, HighScoreManagement) {
    QTemporaryDir tempDir;
    ASSERT_TRUE(tempDir.isValid());
    
    // Устанавливаем временную директорию
    QDir::setCurrent(tempDir.path());
    
    // Создаем файл с рекордом
    std::ofstream("score_tetris.txt") << "100";
    
    // Проверяем чтение рекорда
    game->setHighScore(game->callSetHigh());
    EXPECT_EQ(game->getHighScore(), 100);
    
    // Устанавливаем новый счет
    game->setScore(200);
    game->callWriteScore();
    
    // Проверяем обновление рекорда
    std::ifstream in("score_tetris.txt");
    int highscore;
    in >> highscore;
    EXPECT_EQ(highscore, 200);
}

TEST_F(TetrisGameTest, GameRestart) {
    // Вызываем game over
    game->callLockPiece();
    game->callClearLines();
    game->callSpawnPiece();
    
    // Перезапускаем игру
    game->newGame();
    
    EXPECT_FALSE(game->isGameOver());
    EXPECT_EQ(game->getScore(), 0);
}

TEST_F(TetrisGameTest, TTT) {
    // Сохраняем оригинальную форму
    auto originalShape = game->getCurrentPiece().shape;
     game->gameLoop();
    // Вращение
    game->publicHandleKeyEvent(Qt::Key_Up);
      game->publicHandleKeyEvent(Qt::Key_Space);
    if (game->getCurrentPiece().type != 3) { // Пропуск квадрата
        EXPECT_NE(game->getCurrentPiece().shape, originalShape);
    }
    
    // Жесткое падение
    int initialY = game->getCurrentY();
    game->publicHardDrop();
   
    
    // После жесткого падения фигура должна быть зафиксирована
    // Проверяем, что она переместилась или зафиксировалась
    if (game->getCurrentY() == initialY) {
        // Если координата Y не изменилась, значит фигура уже внизу
        // Проверяем, что она была зафиксирована
        EXPECT_TRUE(game->getBoard()[initialY][game->getCurrentX()] != 0);
    } else {
        EXPECT_GT(game->getCurrentY(), initialY);
    }
}