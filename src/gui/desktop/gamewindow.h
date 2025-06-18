#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include <QPainter>
#include "../../brick_game/help/input.h"
#include "../../brick_game/snake/game.h"

class GameWindow : public QWidget
{
  Q_OBJECT
  friend Game;

public:
  explicit GameWindow(QWidget *parent = nullptr);
  void paintEvent(QPaintEvent *event) override;
  void Set_Game_type(int gameType);
  void Start_Game();
  Game *getGame() const { return m_game; }

protected:
  void keyPressEvent(QKeyEvent *event) override;

private:
  int m_ItemSize = 10;
  Game *m_game; 
   int m_gameType;

};

#endif // GAMEWINDOW_H