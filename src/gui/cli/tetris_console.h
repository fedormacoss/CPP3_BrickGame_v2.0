#ifndef TETRIS_CONSOLE
#define TETRIS_CONSOLE

#include <termios.h>
#include <unistd.h>

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

#include "../../brick_game/tetris/tetrisgame.h"

class ConsoleTetrisAdapter {
 public:
  ConsoleTetrisAdapter() : game(nullptr), m_paused(false) {
    initTermios(0);
    game = new s21::TetrisGame();
    game->newGame();

    // Останавливаем Qt-таймер, так как будем использовать свой
    game->getTimer()->stop();
  }

  ~ConsoleTetrisAdapter() {
    restoreTermios();
    if (game) delete game;
  }

  void run() {
    auto lastUpdate = std::chrono::steady_clock::now();

    while (!game->isGameOver()) {
      // Обработка ввода без ожидания
      handleInput();

      // Автономное движение по таймеру (только если не на паузе)
      if (!m_paused) {
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                           currentTime - lastUpdate)
                           .count();

        // Рассчитываем интервал на основе уровня
        int interval = calculateInterval();

        if (elapsed > interval) {
          game->callGameLoop();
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
    // Базовая скорость 500ms минус 40ms за каждый уровень
    return 500 - (game->getLevel() - 1) * 40;
  }

  void handleInput() {
    char c;
    while (read(STDIN_FILENO, &c, 1) > 0) {
      if (c == 'q') {
        game->gameOver();
        return;
      }

      if (c == 'p') {
        // Переключаем паузу
        m_paused = !m_paused;
        continue;
      }

      if (game->isGameOver() || m_paused) continue;

      switch (c) {
        case 'a':
          game->publicHandleKeyEvent(Qt::Key_Left);
          break;
        case 'd':
          game->publicHandleKeyEvent(Qt::Key_Right);
          break;
        case 's':
          game->publicHandleKeyEvent(Qt::Key_Down);
          break;
        case 'w':
          game->publicHandleKeyEvent(Qt::Key_Up);
          break;
        case ' ':
          game->publicHandleKeyEvent(Qt::Key_Space);
          break;
      }
    }
  }

  void render() {
    system("clear");
    std::cout << "Score: " << game->getScore()
              << " High Score: " << game->getHighScore()
              << " Level: " << game->getLevel() << std::endl;
    std::cout << "Controls: WASD-move, P-pause, Q-quit, Space-drop"
              << std::endl;

    if (m_paused) {
      std::cout << "======= PAUSED =======" << std::endl;
    }

    // Получаем игровое поле
    auto board = game->getBoard();
    auto currentPiece = game->getCurrentPiece();
    int curX = game->getCurrentX();
    int curY = game->getCurrentY();

    // Создаем временное поле для отрисовки с текущей фигурой
    std::vector<std::vector<int>> display;
    display.reserve(board.size());

    for (const auto &row : board) {
      std::vector<int> stdRow;
      stdRow.reserve(row.size());
      for (auto val : row) {
        stdRow.push_back(val);
      }
      display.push_back(stdRow);
    }

    // Добавляем текущую фигуру на поле
    for (int y = 0; y < currentPiece.size; y++) {
      for (int x = 0; x < currentPiece.size; x++) {
        if (currentPiece.shape[y][x] && curY + y >= 0 &&
            curY + y < BOARD_HEIGHT && curX + x >= 0 &&
            curX + x < BOARD_WIDTH) {
          display[curY + y][curX + x] = currentPiece.type + 1;
        }
      }
    }

    // Отрисовка верхней границы
    std::cout << "┌";
    for (int x = 0; x < BOARD_WIDTH; x++) std::cout << "──";
    std::cout << "┐" << std::endl;

    // Отрисовка игрового поля
    for (int y = 0; y < BOARD_HEIGHT; y++) {
      std::cout << "│";
      for (int x = 0; x < BOARD_WIDTH; x++) {
        if (display[y][x] > 0) {
          // Используем разные символы для разных типов фигур
          const char *symbols = " IJSZLOT";
          std::cout << symbols[display[y][x]] << " ";
        } else {
          std::cout << "  ";
        }
      }
      std::cout << "│";

      // Отрисовка следующей фигуры справа
      if (y == 0) {
        std::cout << "  Next piece:";
      } else if (y >= 2 && y < 2 + game->getNextPiece().size) {
        auto nextPiece = game->getNextPiece();
        std::cout << "  ";
        for (int x = 0; x < nextPiece.size; x++) {
          if (nextPiece.shape[y - 2][x]) {
            std::cout << "[]";
          } else {
            std::cout << "  ";
          }
        }
      }

      std::cout << std::endl;
    }

    // Отрисовка нижней границы
    std::cout << "└";
    for (int x = 0; x < BOARD_WIDTH; x++) std::cout << "──";
    std::cout << "┘" << std::endl;

    if (game->isGameOver())
      std::cout << "GAME OVER! Press 'Q' to quit" << std::endl;
  }

  s21::TetrisGame *game;
  struct termios oldt, newt;
  bool m_paused;  // Флаг состояния паузы
};

#endif