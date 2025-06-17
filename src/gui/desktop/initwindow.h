#ifndef INITWINDOW_H
#define INITWINDOW_H

#include <QWidget>
#include <QPainter>
#include"../../brick_game/help/input.h"  

class InitWindow : public QWidget
{
    Q_OBJECT
public:
    explicit InitWindow(QWidget *parent = nullptr);
    
signals:
    void gameSelected(int gameType);  
    
protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    
private:
    int m_selectedGame = 0;  // 0 - ничего, 1 - змейка, 2 - тетрис
};

#endif // INITWINDOW_H