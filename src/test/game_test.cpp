#include "brick_game/snake/game.h"
#include <gtest/gtest.h>
//#include "game.h"

class GameTest : public ::testing::Test {
    friend class Game;
protected:
    Game* game;
    
    void SetUp() override {
        game = new Game();
        game->set_width(300);
        game->set_height(300);
        game->startnewgame();
    }
    
    void TearDown() override {
        game->stopGame();
        delete game;
    }
};

TEST_F(GameTest, Initialization) {
    
    ASSERT_NE(game->m_snake, nullptr);
    ASSERT_NE(game->m_food, nullptr);
    EXPECT_EQ(game->m_snake->m_snakebody.size(), 4);
    EXPECT_FALSE(game->m_isgmaeover);
    EXPECT_EQ(game->m_score, 0);
}

// TEST_F(GameTest, MovementAndBoundary) {
//     auto head = game->m_snake->m_snakebody.first();
//     int initialX = head->m_x;
//     int initialY = head->m_y;
    
//     // Test right movement
//     game->handleKeyPress(new QKeyEvent(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier));
//     game->movesnakeslot();
//     EXPECT_EQ(game->m_snake->m_snakebody[0]->m_x, initialX + 1);
    
//     // Test boundary wrap
//     head->m_x = game->m_fillsize_x - 1;
//     game->handleKeyPress(new QKeyEvent(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier));
//     game->movesnakeslot();
//     EXPECT_EQ(game->m_snake->m_snakebody[0]->m_x, 0);
// }

// TEST_F(GameTest, FoodConsumption) {
//     // Place food at snake head position
//     game->m_food->m_x = game->m_snake->m_snakebody[0]->m_x + 1;
//     game->m_food->m_y = game->m_snake->m_snakebody[0]->m_y;
    
//     int initialSize = game->m_snake->m_snakebody.size();
//     game->movesnakeslot();
    
//     EXPECT_EQ(game->m_snake->m_snakebody.size(), initialSize + 1);
//     EXPECT_EQ(game->m_score, 1);
// }

// TEST_F(GameTest, CollisionDetection) {
//     // Force collision with self
//     auto head = game->m_snake->m_snakebody[0];
//     game->m_snake->m_snakebody.append(new SnakeItem(head->m_x, head->m_y));
    
//     game->movesnakeslot();
//     EXPECT_TRUE(game->m_isgmaeover);
// }

// TEST_F(GameTest, ScoreAndLevel) {
//     // Simulate 5 food consumptions
//     for (int i = 0; i < 5; i++) {
//         game->m_score = i;
//         game->change_level();
//     }
    
//     EXPECT_EQ(game->m_level, 2);
//     EXPECT_TRUE(game->m_movesnaketimer->interval() < 100);
// }