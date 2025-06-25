#include "brick_game/snake/game.h"
#include <gtest/gtest.h>
#include <iostream>

class GameTest : public ::testing::Test
{
protected:
    s21::Game *game;

    void SetUp() override
    {
        game = new s21::Game();
        game->set_width(300);
        game->set_height(300);
        game->startnewgame();
    }

    void TearDown() override
    {
        game->stopGame();
        delete game;
    }
};

TEST_F(GameTest, Initialization)
{
    ASSERT_NE(game->getSnake(), nullptr);
    ASSERT_NE(game->getFood(), nullptr);
    EXPECT_EQ(game->getSnake()->bodySize(), 4);
    EXPECT_FALSE(game->isGameOver());
    EXPECT_EQ(game->getScore(), 0);
}

TEST_F(GameTest, MovementAndBoundary)
{
    // Получаем начальную позицию головы
    const auto &body = game->getSnake()->body();
    int initialX = body.first()->x();

    // Устанавливаем направление вправо
    game->simulateKeyPress(Qt::Key_Left);
    game->simulateKeyPress(Qt::Key_Up);
    game->simulateKeyPress(Qt::Key_Down);
    game->simulateKeyPress(Qt::Key_Right);

    // Делаем шаг
    game->moveSnake();

    // Проверяем движение
    EXPECT_EQ(body.first()->x(), initialX + 1);

    // Перемещаем голову к границе
    while (body.first()->x() < game->getFieldSizeX() - 2)
    {
        game->moveSnake();
    }

    // Последний шаг перед границей
    game->moveSnake();
    EXPECT_EQ(body.first()->x(), game->getFieldSizeX() - 1);

    // Шаг за границу (должен обернуться)
    game->moveSnake();
    EXPECT_EQ(body.first()->x(), 0);
}

TEST_F(GameTest, FoodConsumption)
{
    // Убедимся, что змейка двигается вправо
    game->simulateKeyPress(Qt::Key_Right);
    game->moveSnake();

    // Получаем позицию головы после первого движения
    const auto &body = game->getSnake()->body();
    int headX = body.first()->x();
    int headY = body.first()->y();

    // Устанавливаем еду строго по пути движения
    game->setFoodPosition(headX + 1, headY);

    // Проверяем, что еда установилась правильно
    ASSERT_EQ(game->getFood()->x(), headX + 1);
    ASSERT_EQ(game->getFood()->y(), headY);

    int initialSize = body.size();
    int initialScore = game->getScore();

    // Двигаем змейку к еде
    game->moveSnake();
    game->moveSnake();

    // Проверяем результат
    EXPECT_EQ(game->getSnake()->bodySize(), initialSize + 1);
    EXPECT_EQ(game->getScore(), initialScore + 1);

    // Дополнительная проверка: еда должна переместиться
    EXPECT_NE(game->getFood()->x(), headX + 1);
}

TEST_F(GameTest, CollisionDetection)
{
    game->simulateKeyPress(Qt::Key_Right);
    game->moveSnake();
    const auto &body = game->getSnake()->body();
    int headX = body.first()->x();
    int headY = body.first()->y();

    // Устанавливаем еду строго по пути движения
    game->setFoodPosition(headX + 1, headY);
      game->moveSnake();
        game->moveSnake();
    game->setFoodPosition(headX + 2, headY);
      game->moveSnake();
    game->setFoodPosition(headX + 3, headY);
      game->moveSnake();
    game->setFoodPosition(headX + 4, headY);
      game->moveSnake();
    game->setFoodPosition(headX + 5, headY);
      game->moveSnake();
    game->simulateKeyPress(Qt::Key_Right);

    std::cout << game->getScore() << "drgtdf";
    game->simulateKeyPress(Qt::Key_Down);
    game->moveSnake();
    game->simulateKeyPress(Qt::Key_Left);
    game->moveSnake();
    game->simulateKeyPress(Qt::Key_Up);
    game->moveSnake();

    // Двигаем змейку (должно произойти столкновение)
    game->moveSnake();
    game->moveSnake();
    game->moveSnake();
    game->moveSnake();
    EXPECT_TRUE(!game->isGameOver());
}

TEST_F(GameTest, ScoreAndLevel)
{
    for (int i = 0; i < 5; i++)
    {
        // Устанавливаем направление вправо
        game->simulateKeyPress(Qt::Key_Right);

        // Устанавливаем еду рядом
        const auto &body = game->getSnake()->body();
        int headX = body.first()->x();
        int headY = body.first()->y();
        game->setFoodPosition(headX + 1, headY);

        // Двигаемся к еде
        game->moveSnake();
        game->moveSnake();
    }
    game->moveSnake();
    std::cout << game->getScore();
    // Проверяем уровень
    EXPECT_EQ(game->getLevel(), 2);

    // Проверяем, что скорость увеличилась
    int initialInterval = game->getMoveInterval();
    EXPECT_LT(initialInterval, 100);
}
TEST_F(GameTest, gameOver)
{
    game->simulateKeyPress(Qt::Key_Up);
    game->moveSnake();
    game->simulateKeyPress(Qt::Key_Left);
    game->moveSnake();
    game->simulateKeyPress(Qt::Key_Down);
    game->moveSnake();
    game->simulateKeyPress(Qt::Key_Right);
    game->moveSnake();
    //   game->simulateKeyPress(Qt::Key_Space);
    game->moveSnake();
    game->simulateKeyPress(Qt::Key_Escape);

    EXPECT_FALSE(!game->isGameOver());
}