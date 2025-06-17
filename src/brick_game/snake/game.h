#ifndef GAME_H
#define GAME_H

#include<QList>
#include<QTimer>
#include<QKeyEvent>
#include<QRandomGenerator>

class SnakeItem;
class Snake;
class Game;

class snakeitem{
    friend snake;
    friend gamefiled;
public:
    snakeitem(int x,int y);
private:
    int m_x,m_y;

};

class snake{
    friend gamefiled;
public:
    snake();
private:
    QList<snakeitem*> m_snakebody;
    int m_snakebeginesize;
    enum snakedirection{
        up,
        down,
        left,
        right
    };
    snakedirection m_snakedirection;
};

class gamefiled
{
    Q_OBJECT
public:
    gamefiled();
protected:


private:
    snake *m_snake;
    snakeitem *m_food;
    int m_snakeitemsize;
    QTimer *m_movesnaketimer;
    int m_fillsize;
    int m_score;
    bool m_ispause;
    bool m_ismoweblok;
    bool m_isgmaeover;
    void setgamestatus();
    void gameover();
    void startnewgame();
    void createfood();
private slots:
    void movesnakeslot();

};
#endif // GAME_H
