#ifndef snake_Console
#define snake_Console
#include <termios.h>
#include <unistd.h>

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

#include "../../brick_game/snake/game.h"

class ConsoleSnakeAdapter {
 public:
  ConsoleSnakeAdapter(int width, int height)
      : width(width),
        height(height),
        game(nullptr),
        lastUpdate(std::chrono::steady_clock::now()) {
    initTermios(0);
    game = new s21::Game();
    game->set_width(width);
    game->set_height(height);
    game->startnewgame();

    // Останавливаем Qt-таймер, так как будем использовать свой
    game->stopGame();
  }

  ~ConsoleSnakeAdapter() {
    restoreTermios();
    if (game) delete game;
  }

  void run() {
    while (!game->isGameOver()) {
      // Обработка ввода без ожидания
      handleInput();

      // Автономное движение по таймеру (только если не на паузе)
      if (!game->isPaused()) {
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                           currentTime - lastUpdate)
                           .count();

        // Рассчитываем интервал на основе уровня
        int interval = calculateInterval();

        if (elapsed > interval) {
          game->moveSnake();
          lastUpdate = currentTime;
        }
      }

      // Отрисовка
      render();
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    render();
  }

 private:
  void initTermios(int echo) {
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= echo ? ECHO : ~ECHO;
    newt.c_cc[VMIN] = 0;  // Неблокирующий ввод
    newt.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  }

  void restoreTermios() { tcsetattr(STDIN_FILENO, TCSANOW, &oldt); }

  int calculateInterval() {
    // Базовая скорость 100ms минус 10ms за каждый уровень
    return 100 - (game->getLevel() - 1) * 10;
  }

  void handleInput() {
    char c;
    while (read(STDIN_FILENO, &c, 1) > 0) {
      if (c == 'q') {
        game->gameover();
        return;
      }

      if (c == 'p') {
        game->setgamestatus();
        continue;
      }

      if (game->isPaused() || game->isGameOver()) continue;

      switch (c) {
        case 'a':
          game->simulateKeyPress(Qt::Key_Left);
          break;
        case 'd':
          game->simulateKeyPress(Qt::Key_Right);
          break;
        case 'w':
          game->simulateKeyPress(Qt::Key_Up);
          break;
        case 's':
          game->simulateKeyPress(Qt::Key_Down);
          break;
        case ' ':
          game->simulateKeyPress(Qt::Key_Space);
          break;
      }
    }
  }

  void render() {
    system("clear");
    std::cout << "Score: " << game->getScore()
              << " High Score: " << game->getHighScore()
              << " Level: " << game->getLevel() << std::endl;
    std::cout << "Controls: WASD-move, P-pause, Q-quit, Space-action"
              << std::endl;

    // Отображаем состояние паузы
    if (game->isPaused()) {
      std::cout << "======= PAUSED =======" << std::endl;
    }

    int fieldSizeX = game->getFieldSizeX();
    int fieldSizeY = game->getFieldSizeY();

    for (int y = 0; y < fieldSizeY; y++) {
      for (int x = 0; x < fieldSizeX; x++) {
        char cell = '.';

        // Отрисовка змейки
        const s21::Snake *snake = game->getSnake();
        if (snake) {
          const QList<s21::SnakeItem *> &body = snake->body();
          for (int i = 0; i < body.size(); i++) {
            if (body[i]->x() == x && body[i]->y() == y) {
              cell = (i == 0) ? 'O' : 'o';
            }
          }
        }

        // Отрисовка еды
        const s21::SnakeItem *food = game->getFood();
        if (food && food->x() == x && food->y() == y) {
          cell = '@';
        }

        std::cout << cell;
      }
      std::cout << std::endl;
    }

    if (game->isGameOver()) std::cout << "GAME OVER!" << std::endl;
  }

  int width;
  int height;
  s21::Game *game;
  std::chrono::steady_clock::time_point lastUpdate;
  struct termios oldt, newt;
};

#endif