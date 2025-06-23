#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include <QPainter>
#include "../../brick_game/help/input.h"
#include "../../brick_game/snake/game.h"
#include "../../brick_game/tetris/tetrisgame.h"

class GameWindow : public QWidget
{
  Q_OBJECT
  friend Game;

public:
 ~GameWindow();
  explicit GameWindow(QWidget *parent = nullptr);
  void paintEvent(QPaintEvent *event) override;
  void Set_Game_type(int gameType);
  void Start_Game();
  Game *getGame()  { return m_game; }
  void setTetrisGame(TetrisGame *game) { m_tetrisGame = game; }
  TetrisGame *getTetrisGame() const { return m_tetrisGame; }

protected:
  void keyPressEvent(QKeyEvent *event) override;

private:
  int m_ItemSize = 10;
    Game *m_game = nullptr;
  int m_gameType;
    TetrisGame *m_tetrisGame = nullptr;
  int m_cellSize;           // Размер клетки для тетриса
};

#endif // GAMEWINDOW_H