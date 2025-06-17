#include"./game.h"


snakeitem::snakeitem(int x, int y)
{
    m_x=x;
    m_y=y;
}

snake::snake()
{
    m_snakebeginesize=4;
    for(int i=0;i<m_snakebeginesize;i++){
        m_snakebody.insert(0,new snakeitem(i,0));
    }
    m_snakedirection=snakedirection::right;
}
