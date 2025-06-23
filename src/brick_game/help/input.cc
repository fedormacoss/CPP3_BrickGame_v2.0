#include "./input.h"
#include <QKeyEvent>
UserAction_t handleInput(int key)
{
    switch (key)
    {
    case Qt::Key_Left:
        return Left;
    case Qt::Key_Right:
        return Right;
    case Qt::Key_Up:
        return Up;
    case Qt::Key_Down:
        return Down;
    case Qt::Key_Space:
        return Action;
    case Qt::Key_P:
        return Pause;
    case Qt::Key_Escape:
        return Terminate;
    case Qt::Key_Enter:
    case Qt::Key_Return:
        return Start;
    default:
        return static_cast<UserAction_t>(-1);
    }
}