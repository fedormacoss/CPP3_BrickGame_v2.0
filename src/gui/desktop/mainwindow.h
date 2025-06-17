#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QGridLayout>

#include "initwindow.h"
#include"./gamewindow.h"
#include"./gamehelpwindow.h"

#include"../../brick_game/help/input.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    ~MainWindow();
    private slots:
    void handleGameSelection(int gameType);
private:
    InitWindow *m_initWindow;
    GameWindow *m_gameWindow;
    GameHelpWindow *m_gameHelpWindow;
    QWidget *m_centralWidget;
    QGridLayout *m_gridLayout;
};
#endif // MAINWINDOW_H
