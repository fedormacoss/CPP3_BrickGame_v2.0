#include "./mainwindow.h"

#include <iostream>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setFixedSize(300, 350);
  m_initWindow = new InitWindow(this);
  m_centralWidget = new QWidget(this);
  m_gridLayout = new QGridLayout();

  connect(m_initWindow, &InitWindow::gameSelected, this,
          &MainWindow::handleGameSelection);

  m_gridLayout->addWidget(m_initWindow, 0, 0);
  m_centralWidget->setLayout(m_gridLayout);
  setCentralWidget(m_centralWidget);
}

void MainWindow::handleGameSelection(int gameType) {
  if (m_gameWindow) {
    delete m_gameWindow;
    m_gameWindow = nullptr;
  }

  if (m_gameHelpWindow) {
    delete m_gameHelpWindow;
    m_gameHelpWindow = nullptr;
  }

  if (m_tetrisGame) {
    delete m_tetrisGame;
    m_tetrisGame = nullptr;
  }

  if (gameType == -1) {
    close();
    return;
  }

  std::cout << "Selected game:" << gameType;

  if (gameType == 1) {
    m_gameWindow = new GameWindow(this);
    m_gameHelpWindow = new GameHelpWindow(this);
    m_game = new s21::Game(this);
    m_gameWindow->Set_Game_type(gameType);

    m_game = m_gameWindow->getGame();

    connect(m_game, &s21::Game::requestGameMenu, this,
            &MainWindow::returnToGameSelection);

    connect(m_game, &s21::Game::ChengeTextSignalsScore, m_gameHelpWindow,
            &GameHelpWindow::chengetextslotScore);

    connect(m_game, &s21::Game::ChengeTextSignalsHighScore, m_gameHelpWindow,
            &GameHelpWindow::chengetextslotHighScore);
    connect(m_game, &s21::Game::levelChanged, m_gameHelpWindow,
            &GameHelpWindow::updateLevel);
    QLayoutItem *item;
    while ((item = m_gridLayout->takeAt(0)) != nullptr) {
      delete item->widget();
      delete item;
    }

    m_gridLayout->addWidget(m_gameWindow, 0, 0);
    m_gridLayout->addWidget(m_gameHelpWindow, 0, 1);
    m_gameWindow->setFocus();
  } else if (gameType == 2) {
    m_gameWindow = new GameWindow(this);
    m_gameHelpWindow = new GameHelpWindow(this);
    m_tetrisGame = new s21::TetrisGame(this);
    m_gameWindow->Set_Game_type(gameType);
    m_gameWindow->setTetrisGame(m_tetrisGame);

    connect(m_tetrisGame, &s21::TetrisGame::needRepaint, m_gameWindow,
            QOverload<>::of(&GameWindow::repaint));
    connect(m_tetrisGame, &s21::TetrisGame::highscoreChanged, m_gameHelpWindow,
            &GameHelpWindow::chengetextslotHighScore);

    connect(m_tetrisGame, &s21::TetrisGame::requestGameMenu, this,
            &MainWindow::returnToGameSelection);

    connect(m_tetrisGame, &s21::TetrisGame::scoreChanged, m_gameHelpWindow,
            &GameHelpWindow::updateScore);
    connect(m_tetrisGame, &s21::TetrisGame::levelChanged, m_gameHelpWindow,
            &GameHelpWindow::updateLevel);
    connect(m_tetrisGame, &s21::TetrisGame::nextPieceChanged, m_gameHelpWindow,
            &GameHelpWindow::updateNextPiece);

    QLayoutItem *item;
    while ((item = m_gridLayout->takeAt(0)) != nullptr) {
      delete item->widget();
      delete item;
    }

    m_gridLayout->addWidget(m_gameWindow, 0, 0);
    m_gridLayout->addWidget(m_gameHelpWindow, 0, 1);
    m_gameWindow->setFocus();

    m_tetrisGame->newGame();
  }
}
void MainWindow::returnToGameSelection() {
  delete m_gameWindow;
  m_gameWindow = nullptr;

  delete m_gameHelpWindow;
  m_gameHelpWindow = nullptr;

  m_initWindow = new InitWindow(this);
  m_gridLayout->addWidget(m_initWindow, 0, 0);
  m_initWindow->setFocus();
  connect(m_initWindow, &InitWindow::gameSelected, this,
          &MainWindow::handleGameSelection);
}
MainWindow::~MainWindow() {}