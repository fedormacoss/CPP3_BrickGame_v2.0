#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QGridLayout>
#include <QMainWindow>

#include "../../brick_game/help/input.h"
#include "./gamehelpwindow.h"
#include "./gamewindow.h"
#include "initwindow.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  MainWindow(QWidget *parent = nullptr);

  ~MainWindow();
 private slots:
  void handleGameSelection(int gameType);
  void returnToGameSelection();

 private:
  InitWindow *m_initWindow = nullptr;
  GameWindow *m_gameWindow = nullptr;
  GameHelpWindow *m_gameHelpWindow = nullptr;
  s21::TetrisGame *m_tetrisGame = nullptr;
  s21::Game *m_game = nullptr;
  QWidget *m_centralWidget;
  QGridLayout *m_gridLayout;
};
#endif  // MAINWINDOW_H
