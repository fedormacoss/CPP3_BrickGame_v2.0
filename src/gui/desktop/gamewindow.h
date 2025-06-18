#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include <QPainter>
#include"../../brick_game/help/input.h"  
#include"../../brick_game/snake/game.h"
 
class GameWindow : public QWidget
{
    Q_OBJECT
    
public:
    explicit GameWindow(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;void Set_Game_type(int gameType){
        m_gameType=gameType;
    }  

protected:

  //  void keyPressEvent(QKeyEvent *event) override;
  
    
private: 
int m_gameType;
};

#endif // GAMEWINDOW_H