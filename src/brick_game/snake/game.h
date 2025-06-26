#ifndef GAME_H
#define GAME_H
#include <gtest/gtest_prod.h>

#include <QKeyEvent>
#include <QList>
#include <QRandomGenerator>
#include <QTimer>
#include <QWidget>
#include <fstream>

#include "../../brick_game/help/input.h"
// #include"../../gui/desktop/gamewindow.h"
class GameWindow;
class ConsoleSnakeAdapter;
class SnakeItem;
class Snake;
class Game;

namespace s21 {
class SnakeItem {
  friend class Snake;
  friend class Game;
  friend class ::GameWindow;
  friend class ::ConsoleSnakeAdapter;

 public:
  SnakeItem(int x, int y);
  int x() const { return m_x; }
  int y() const { return m_y; }

 private:
  int m_x, m_y;
};

class Snake {
  friend class Game;
  friend class ::GameWindow;
  friend class ::ConsoleSnakeAdapter;

 public:
  Snake();
  ~Snake();
  int bodySize() const { return m_snakebody.size(); }
  const QList<SnakeItem *> &body() const { return m_snakebody; }

 private:
  FRIEND_TEST(GameTest, Initialization);
  QList<SnakeItem *> m_snakebody;
  int m_snakebeginesize;
  enum snakedirection { up, down, left, right };
  snakedirection m_snakedirection;
};

class Game : public QWidget {
  Q_OBJECT
  friend class ::GameWindow;
  friend class ::ConsoleSnakeAdapter;

 public:
  void handleKeyRelease(QKeyEvent *event);
  // gets

  int getWidth() const { return m_widht; }
  int getHeight() const { return m_height; }
  int getSnakeItemSize() const { return m_snakeitemsize; }
  bool isPaused() const { return m_ispause; }
  bool isGameOver() const { return m_isgmaeover; }
  int getScore() const { return m_score; }
  int getHighScore() const { return m_high_score; }
  int getLevel() const { return m_level; }
  const QString &getText() const { return m_text; }
  const Snake *getSnake() const { return m_snake; }
  const SnakeItem *getFood() const { return m_food; }
  int getFieldSizeX() const { return m_fillsize_x; }
  int getFieldSizeY() const { return m_fillsize_y; }
  int getMoveInterval() const;
  void simulateKeyPress(Qt::Key key);
  void moveSnake();
  void setFoodPosition(int x, int y);
  void addSnakeBodyPart(int x, int y);

// end
#ifdef QT_NO_KEYWORDS
  void startnewgame();
  void movesnakeslot();
  void set_width(int m_widht);
  void set_height(int m_height);
#endif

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
  bool m_isAccelerated;
  int m_high_score;
  int m_level;

  QString m_text;
  void setgamestatus();
#ifndef QT_NO_KEYWORDS

  void set_width(int m_widht);
  void set_height(int m_height);
  void startnewgame();
#endif

  void gameover();
  void createfood();
  int set_high();
  void write_score();
  void change_level();
#ifndef QT_NO_KEYWORDS
 private slots:
  void movesnakeslot();
#endif
};
}  // namespace s21
#endif  // GAME_H