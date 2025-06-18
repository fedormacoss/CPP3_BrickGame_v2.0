#ifndef GAMEHELPWINDOW_H
#define GAMEHELPWINDOW_H

#include <QWidget>
#include <QPainter>
#include"../../brick_game/help/input.h"  

class GameHelpWindow : public QWidget
{
    Q_OBJECT
public:
    explicit GameHelpWindow(QWidget *parent = nullptr);
    

protected:
    void paintEvent(QPaintEvent *event) override;
public slots:
    void chengetextslotScore(QString text);
private:
QString m_text;
};

#endif // GAMEHELPWINDOW_H