#ifndef GAMEHELPWINDOW_H
#define GAMEHELPWINDOW_H

#include <QWidget>
#include <QPainter>
#include "../../brick_game/help/input.h"
#include "../../brick_game/tetris/tetrisgame.h"
class GameHelpWindow : public QWidget
{
    Q_OBJECT
public:
    explicit GameHelpWindow(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
public slots:
    void chengetextslotScore(int newScore);
    void chengetextslotHighScore(int newScorehigh);
    void updateScore(int newScore);
    void updateLevel(int newLevel);
    void updateNextPiece();

private:
    QString m_text;
    QString m_htext;
    int m_newScorehigh;
    int m_score;
    int m_level;
    TetrisGame::Tetromino m_nextPiece = {};
};

#endif // GAMEHELPWINDOW_H