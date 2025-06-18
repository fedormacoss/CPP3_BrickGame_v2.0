#include "./gamewindow.h"
GameWindow::GameWindow(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(250, 300);
    setFocusPolicy(Qt::StrongFocus);
   
}
void GameWindow::paintEvent(QPaintEvent *event)
{
     Start_Game();///

    Q_UNUSED(event);
    QPainter painter;
    painter.begin(this);
    if(m_game->m_isgmaeover){
        painter.setFont(QFont("Arial",10,700));
painter.drawText(QRect(0, 0, width(), height()), Qt::AlignCenter, 
                 QString("game  over score %1").arg(m_game->m_score));        return;}
    painter.drawRect(0,0,width()-1,height()-1);
    //paint snake
    for (int i=0;i<m_game->m_snake->m_snakebody.size();i++) {
        painter.drawEllipse(m_game->m_snake->m_snakebody[i]->m_x*m_ItemSize,m_game->m_snake->m_snakebody[i]->m_y*m_ItemSize,m_ItemSize,m_ItemSize);

    }
    painter.drawEllipse(m_game->m_food->m_x*m_ItemSize,m_game->m_food->m_y*m_ItemSize,m_ItemSize,m_ItemSize);
    painter.end();
}
void GameWindow::Start_Game()
{
    if(m_gameType==1){
        m_game=new Game;
        m_gameType=0;
            connect(m_game, &Game::needRepaint, this, QOverload<>::of(&Game::repaint));

    }
}

void GameWindow::Set_Game_type(int gameType)
{
    m_gameType = gameType;
}