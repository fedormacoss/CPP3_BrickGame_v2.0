#ifndef GAME_H
#define GAME_H
#include <QWidget>
#include <QList>
#include <QTimer>
#include <QKeyEvent>
#include <QRandomGenerator>
#include"../../brick_game/help/input.h"  
// #include"../../gui/desktop/gamewindow.h"
class SnakeItem;
class Snake;
class Game;

class SnakeItem
{
    friend Snake;
    friend Game;
    friend class GameWindow;

public:
    SnakeItem(int x, int y);

private:
    int m_x, m_y;
};

class Snake
{
    friend Game;
    friend class GameWindow;

public:
    Snake();

private:
    QList<SnakeItem *> m_snakebody;
    int m_snakebeginesize;
    enum snakedirection
    {
        up,
        down,
        left,
        right
    };
    snakedirection m_snakedirection;
};

class Game : public QWidget
{
Q_OBJECT
    friend class GameWindow;

public:
    Game();

protected:
    void keyPressEvent(QKeyEvent *event) ;
signals:
    void needRepaint();
private:
    Snake *m_snake;
    SnakeItem *m_food;
    int m_snakeitemsize;
    QTimer *m_movesnaketimer;
    int m_fillsize;
    int m_score;
    bool m_ispause;
    bool m_ismoweblok;
    bool m_isgmaeover;
    void setgamestatus();
    
    //  void gameover();
    void startnewgame();
    //  void createfood();

private slots:
    void movesnakeslot();
};
#endif // GAME_H