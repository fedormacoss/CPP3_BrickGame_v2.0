#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <QWidget>
#include <QPainter>
#include"../../brick_game/help/input.h"  

class GameWindow : public QWidget
{
    Q_OBJECT
public:
    explicit GameWindow(QWidget *parent = nullptr);
    

protected:
    void paintEvent(QPaintEvent *event) override;
  //  void keyPressEvent(QKeyEvent *event) override;
    
private:
};

#endif // GAMEWINDOW_H