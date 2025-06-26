#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QPainter>
#include <QWidget>

#include "../../brick_game/help/input.h"
#include "../../brick_game/snake/game.h"
#include "../../brick_game/tetris/tetrisgame.h"
// namespace s21 {
//     class Game;
// }
class GameWindow : public QWidget {
  Q_OBJECT
  friend Game;

 public:
  ~GameWindow();
  explicit GameWindow(QWidget *parent = nullptr);
  void paintEvent(QPaintEvent *event) override;
  void Set_Game_type(int gameType);
  void Start_Game();
  s21::Game *getGame() { return m_game; }
  void setTetrisGame(s21::TetrisGame *game) { m_tetrisGame = game; }
  s21::TetrisGame *getTetrisGame() const { return m_tetrisGame; }

 protected:
  void keyPressEvent(QKeyEvent *event) override;
  void keyReleaseEvent(QKeyEvent *event) override;

 private:
  int m_ItemSize = 10;
  s21::Game *m_game = nullptr;
  int m_gameType;
  s21::TetrisGame *m_tetrisGame = nullptr;
  int m_cellSize;
};

#endif  // GAMEWINDOW_H