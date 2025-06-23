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
    if (m_gameWindow)
    {
        delete m_gameWindow;
        m_gameWindow = nullptr;
    }

    if (m_gameHelpWindow)
    {
        delete m_gameHelpWindow;
        m_gameHelpWindow = nullptr;
    }

    // // Удаление игровых объектов
    // if (m_game) {
    //     delete m_game;
    //     m_game = nullptr;
    // }

    if (m_tetrisGame)
    {
        delete m_tetrisGame;
        m_tetrisGame = nullptr;
    }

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
        // Создаем только необходимые объекты
        m_gameWindow = new GameWindow(this);
        m_gameHelpWindow = new GameHelpWindow(this);
        m_game = new Game(this);
        m_gameWindow->Set_Game_type(gameType);

          m_game = m_gameWindow->getGame();

         connect(m_game, &Game::requestGameMenu, this, &MainWindow::returnToGameSelection);

         connect(m_game, &Game::ChengeTextSignalsScore,m_gameHelpWindow, &GameHelpWindow::chengetextslotScore);

        // connect(m_game, &Game::ChengeTextSignalsHighScore,
        //         m_gameHelpWindow, &GameHelpWindow::chengetextslotHighScore);

        // Очищаем layout перед добавлением новых виджетов
        QLayoutItem *item;
        while ((item = m_gridLayout->takeAt(0)) != nullptr)
        {
            delete item->widget();
            delete item;
        }

        m_gridLayout->addWidget(m_gameWindow, 0, 0);
        m_gridLayout->addWidget(m_gameHelpWindow, 0, 1);
        m_gameWindow->setFocus();
    }
    else if (gameType == 2)
    {
        m_gameWindow = new GameWindow(this);
        m_gameHelpWindow = new GameHelpWindow(this);
        m_tetrisGame = new TetrisGame(this); // Создаем с родителем

        m_gameWindow->Set_Game_type(gameType);
        m_gameWindow->setTetrisGame(m_tetrisGame);

        // Подключение сигналов
        connect(m_tetrisGame, &TetrisGame::needRepaint,
                m_gameWindow, QOverload<>::of(&GameWindow::repaint));

        connect(m_tetrisGame, &TetrisGame::scoreChanged,
                m_gameHelpWindow, &GameHelpWindow::updateScore);
        connect(m_tetrisGame, &TetrisGame::levelChanged,
                m_gameHelpWindow, &GameHelpWindow::updateLevel);
        connect(m_tetrisGame, &TetrisGame::nextPieceChanged,
                m_gameHelpWindow, &GameHelpWindow::updateNextPiece);

        // Очищаем layout
        QLayoutItem *item;
        while ((item = m_gridLayout->takeAt(0)) != nullptr)
        {
            delete item->widget();
            delete item;
        }

        m_gridLayout->addWidget(m_gameWindow, 0, 0);
        m_gridLayout->addWidget(m_gameHelpWindow, 0, 1);
        m_gameWindow->setFocus();

        m_tetrisGame->newGame(); // Запуск игры
    }
}
void MainWindow::returnToGameSelection()
{
    // Удаляем текущие игровые окна
    delete m_gameWindow;
    m_gameWindow = nullptr;

    delete m_gameHelpWindow;
    m_gameHelpWindow = nullptr;

    // Восстанавливаем окно выбора игры
    m_initWindow = new InitWindow(this);
    m_gridLayout->addWidget(m_initWindow, 0, 0);
    m_initWindow->setFocus();
    // Подключаем сигнал снова
    connect(m_initWindow, &InitWindow::gameSelected,
            this, &MainWindow::handleGameSelection);
}
MainWindow::~MainWindow()
{
}