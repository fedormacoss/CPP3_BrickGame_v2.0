#ifndef GAME_H
#define GAME_H
#include <QWidget>
#include <QList>
#include <QTimer>
#include <QKeyEvent>
#include <QRandomGenerator>
#include "../../brick_game/help/input.h"
#include <fstream>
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
~Snake();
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
    explicit Game(QWidget* parent = nullptr);
    //Game();
    ~Game();
    void stopGame();    
    virtual void handleKeyPress(QKeyEvent *event);
signals:
    void requestGameMenu();
    void needRepaint();
    void ChengeTextSignalsScore(int text);
    void ChengeTextSignalsHighScore(int newScorehigh);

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
    int m_high_score;

    QString m_text;
    
    void setgamestatus();
    void set_width(int m_widht);
    void set_height(int m_height);
    void gameover();
    void startnewgame();
    void createfood();
    void set_high();

private slots:
    void movesnakeslot();
};
#endif // GAME_H