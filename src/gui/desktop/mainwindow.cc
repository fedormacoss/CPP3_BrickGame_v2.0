#include "./mainwindow.h"
#include <iostream>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setFixedSize(300, 350);
    m_initWindow = new InitWindow(this);
    m_centralWidget = new QWidget(this);
    m_gridLayout = new QGridLayout();

    // Подключаем сигнал выбора игры
    connect(m_initWindow, &InitWindow::gameSelected,
            this, &MainWindow::handleGameSelection);

    m_gridLayout->addWidget(m_initWindow, 0, 0);
    m_centralWidget->setLayout(m_gridLayout);
    setCentralWidget(m_centralWidget);
}

void MainWindow::handleGameSelection(int gameType)
{
    if (gameType == -1)
    {
        // Закрываем приложение при нажатии Escape
        close();
        return;
    }

    std::cout << "Selected game:" << gameType;

    // Здесь можно:
    // 1. Скрыть/удалить InitWindow
    // 2. Создать и показать выбранную игру
    // 3. Переключиться на игровой экран
    // delete m_initWindow;
    // Пример:
    if (gameType == 1)
    {
        std::cout << "Starting Snake game...";
        // Создаем и показываем игру "Змейка"
        delete m_initWindow;
        m_gameWindow = new GameWindow;
        m_gameHelpWindow = new GameHelpWindow;

        m_gameWindow->Set_Game_type(gameType);
        Game *game = m_gameWindow->getGame();
        connect(game, &Game::ChengeTextSignalsScore, m_gameHelpWindow, &GameHelpWindow::chengetextslotScore);

        m_gridLayout->addWidget(m_gameWindow, 0, 0);
        m_gridLayout->addWidget(m_gameHelpWindow, 0, 1);
        m_gameWindow->setFocus();
        m_gameWindow->setFocusPolicy(Qt::StrongFocus);
        m_centralWidget->setLayout(m_gridLayout);
        setCentralWidget(m_centralWidget);
    }
    else if (gameType == 2)
    {
        std::cout << "Starting Tetris game...";

        // Создаем и показываем игру "Тетрис"
    }
}
MainWindow::~MainWindow()
{
}