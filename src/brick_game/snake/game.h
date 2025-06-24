#ifndef GAME_H
#define GAME_H
#include <QKeyEvent>
#include <QList>
#include <QRandomGenerator>
#include <QTimer>
#include <QWidget>
#include <fstream>
#include <gtest/gtest_prod.h>
#include "../../brick_game/help/input.h"
// #include"../../gui/desktop/gamewindow.h"
class SnakeItem;
class Snake;
class Game;
class GameTest; 

class SnakeItem {
  friend Snake;
  friend Game;
  friend class GameWindow;
friend class GameTest; 
 public:
  SnakeItem(int x, int y);

 private:
  int m_x, m_y;
};

class Snake {
  friend Game;
  friend class GameWindow;
  friend class GameTest; 

 public:
  Snake();
  ~Snake();

 private:
 FRIEND_TEST(GameTest, Initialization);
  QList<SnakeItem *> m_snakebody;
  int m_snakebeginesize;
  enum snakedirection { up, down, left, right };
  snakedirection m_snakedirection;
};

class Game : public QWidget {
  Q_OBJECT
  friend class GameWindow;
  
 public:
  explicit Game(QWidget *parent = nullptr);
  // Game();
  ~Game();
  void stopGame();
    #ifndef QT_NO_KEYWORDS
  virtual void handleKeyPress(QKeyEvent *event);

 signals:
  void requestGameMenu();
  void needRepaint();
  void ChengeTextSignalsScore(int text);
  void ChengeTextSignalsHighScore(int newScorehigh);
  void levelChanged(int newLevel);
#endif
 private:
 friend class GameTest;

  int m_widht;
  int m_height;
  int m_snakeitemsize;
  Snake *m_snake;
  SnakeItem *m_food;

  QTimer *m_movesnaketimer = nullptr;
  bool m_ispause;
  bool m_isgmaeover;
  bool m_ismoweblok;
  int m_score;

  int m_fillsize_x;
  int m_fillsize_y;
  int m_high_score;
  int m_level;

  QString m_text;
FRIEND_TEST(GameTest, Initialization);
  void setgamestatus();
  void set_width(int m_widht);
  void set_height(int m_height);
  void gameover();
  void startnewgame();
  void createfood();
  int set_high();
  void write_score();
  void change_level();
#ifndef QT_NO_KEYWORDS
 private slots:
  void movesnakeslot();
  #endif
};
#endif  // GAME_H