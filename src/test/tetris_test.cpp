#include <gtest/gtest.h>
#include "../brick_game/tetris/tetrisgame.h"


class TetrisGameTest : public ::testing::Test {
protected:
    TetrisGame* game;
    
    void SetUp() override {
        game = new TetrisGame();
        game->newGame();
    }
    
    void TearDown() override {
        delete game;
    }
};

// TEST_F(TetrisGameTest, GameInitialization) {
//     EXPECT_FALSE(game->isGameOver());
//     EXPECT_EQ(game->getScore(), 0);
//     EXPECT_EQ(game->getLevel(), 1);
//     EXPECT_NE(game->getCurrentPiece().size, 0);
//     EXPECT_NE(game->getNextPiece().size, 0);
// }

// TEST_F(TetrisGameTest, PieceMovement) {
//     int initialX = game->getCurrentX();
    
//     // Test valid move
//     EXPECT_TRUE(game->tryMove(game->getCurrentPiece(), initialX + 1, 0));
//     game->handleKeyEvent(Qt::Key_Right);
//     EXPECT_EQ(game->getCurrentX(), initialX + 1);
    
//     // Test invalid move (wall collision)
//     for (int i = 0; i < BOARD_WIDTH; i++) game->handleKeyEvent(Qt::Key_Right);
//     EXPECT_LT(game->getCurrentX(), BOARD_WIDTH);
// }

// TEST_F(TetrisGameTest, PieceRotation) {
//     auto original = game->getCurrentPiece().shape;
//     game->handleKeyEvent(Qt::Key_Up);
//     EXPECT_NE(game->getCurrentPiece().shape, original);
// }

// TEST_F(TetrisGameTest, LineClearing) {
//     // Fill bottom row
//     auto& board = const_cast<QVector<QVector<int>>&>(game->getBoard());
//     for (int x = 0; x < BOARD_WIDTH; x++) {
//         board[BOARD_HEIGHT-1][x] = 1;
//     }
    
//     game->clearLines();
//     EXPECT_EQ(game->getScore(), 100);
//     EXPECT_TRUE(std::all_of(board[BOARD_HEIGHT-1].begin(), 
//                            board[BOARD_HEIGHT-1].end(),
//                            [](int cell) { return cell == 0; }));
// }

// TEST_F(TetrisGameTest, GameOver) {
//     // Force collision at spawn
//     auto& board = const_cast<QVector<QVector<int>>&>(game->getBoard());
//     board[0][BOARD_WIDTH/2] = 1;
    
//     game->spawnPiece();
//     EXPECT_TRUE(game->isGameOver());
// }