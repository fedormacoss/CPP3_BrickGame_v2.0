#include "./game.h"
#include <QDebug> // Добавлено для отладки

SnakeItem::SnakeItem(int x, int y) : m_x(x), m_y(y) {}

Snake::Snake() {
    m_snakebeginesize = 4;
    for (int i = 0; i < m_snakebeginesize; i++) {
        m_snakebody.insert(0, new SnakeItem(i, 0));
    }
    m_snakedirection = snakedirection::right;
}

Game::Game() :
    m_widht(0),          // 1
    m_height(0),         // 2
    m_snakeitemsize(10), // 3
    m_snake(nullptr),    // 4
    m_food(nullptr),
    m_movesnaketimer(nullptr),
    m_ispause(false),
    m_isgmaeover(false),
    m_ismoweblok(false),
    m_score(0),
    m_fillsize_x(0),
    m_fillsize_y(0)
{
    // startnewgame() вынесен из конструктора
}

void Game::startnewgame() {
    // Удаляем предыдущие объекты, если они есть
    if (m_snake) delete m_snake;
    if (m_food) delete m_food;
    if (m_movesnaketimer) delete m_movesnaketimer;

    // Проверяем, что размеры установлены
    if (m_widht <= 0 || m_height <= 0) {
        qDebug() << "Invalid game size:" << m_widht << "x" << m_height;
        return;
    }

    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;
    m_ispause = false;
    m_isgmaeover = false;
    m_ismoweblok = false;
    m_snake = new Snake();
    m_food = new SnakeItem(10, 10);

    m_movesnaketimer = new QTimer(this); // Родитель для автоматического удаления
    connect(m_movesnaketimer, &QTimer::timeout, this, &Game::movesnakeslot);
    m_movesnaketimer->start(100);

    m_score = 0;
    createfood(); // Создаем первую еду
}

void Game::set_width(int widht) {
    m_widht = widht;
}

void Game::set_height(int height) {
    m_height = height;
}

void Game::handleKeyPress(QKeyEvent *event) {
    if (!m_snake) return; // Защита
    
    if (event->key() == Qt::Key_Space) {
        if (m_isgmaeover) {
            startnewgame();
            return;
        }
        m_ispause = !m_ispause;
        setgamestatus();
    }

    if (m_ispause || m_isgmaeover) return;

    // Убраны лишние проверки направления
    switch (event->key()) {
        case Qt::Key_Left: 
            if (m_snake->m_snakedirection != Snake::snakedirection::right)
                m_snake->m_snakedirection = Snake::snakedirection::left;
            break;
        case Qt::Key_Up:
            if (m_snake->m_snakedirection != Snake::snakedirection::down)
                m_snake->m_snakedirection = Snake::snakedirection::up;
            break;
        case Qt::Key_Right:
            if (m_snake->m_snakedirection != Snake::snakedirection::left)
                m_snake->m_snakedirection = Snake::snakedirection::right;
            break;
        case Qt::Key_Down:
            if (m_snake->m_snakedirection != Snake::snakedirection::up)
                m_snake->m_snakedirection = Snake::snakedirection::down;
            break;
    }

    emit needRepaint();
}

void Game::setgamestatus() {
    if (m_ispause) {
        if (m_movesnaketimer) m_movesnaketimer->stop();
    } else {
        if (m_movesnaketimer) m_movesnaketimer->start(100);
    }
}

void Game::movesnakeslot() {
    if (!m_snake || m_snake->m_snakebody.isEmpty()) return;
    
    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;
    
    SnakeItem* head = m_snake->m_snakebody[0];
    SnakeItem *newsnakeitem = nullptr;
    
    switch (m_snake->m_snakedirection) {
        case Snake::snakedirection::right: 
            newsnakeitem = new SnakeItem(head->m_x + 1, head->m_y);
            break;
        case Snake::snakedirection::left:
            newsnakeitem = new SnakeItem(head->m_x - 1, head->m_y);
            break;
        case Snake::snakedirection::up:
            newsnakeitem = new SnakeItem(head->m_x, head->m_y - 1);
            break;
        case Snake::snakedirection::down:
            newsnakeitem = new SnakeItem(head->m_x, head->m_y + 1);
            break;
    }
    if (!newsnakeitem) {
        newsnakeitem = new SnakeItem(head->m_x, head->m_y);
    }
    // Обработка границ
    if (newsnakeitem->m_x >= m_fillsize_x) newsnakeitem->m_x = 0;
    else if (newsnakeitem->m_x < 0) newsnakeitem->m_x = m_fillsize_x - 1;
    if (newsnakeitem->m_y >= m_fillsize_y) newsnakeitem->m_y = 0;
    else if (newsnakeitem->m_y < 0) newsnakeitem->m_y = m_fillsize_y - 1;

    // Проверка съедания еды
    if (head->m_x == m_food->m_x && head->m_y == m_food->m_y) {
        m_score++;
        createfood();
        emit ChengeTextSignalsScore("Score: " + QString::number(m_score));
    } else {
        delete m_snake->m_snakebody.takeLast();
    }

    // Проверка столкновения с собой
    for (SnakeItem* item : m_snake->m_snakebody) {
        if (newsnakeitem->m_x == item->m_x && newsnakeitem->m_y == item->m_y) {
            gameover();
            break;
        }
    }

    if (!m_isgmaeover) {
        m_snake->m_snakebody.prepend(newsnakeitem);
    }
    
    emit needRepaint();
}

void Game::createfood() {
    if (!m_food) m_food = new SnakeItem(0, 0);
    
    do {
        m_food->m_x = QRandomGenerator::global()->bounded(0, m_fillsize_x);
        m_food->m_y = QRandomGenerator::global()->bounded(0, m_fillsize_y);
        
        bool collision = false;
        for (SnakeItem* item : m_snake->m_snakebody) {
            if (m_food->m_x == item->m_x && m_food->m_y == item->m_y) {
                collision = true;
                break;
            }
        }
        if (!collision) break;
    } while (true);
}

void Game::gameover() {
    m_isgmaeover = true;
    if (m_movesnaketimer) m_movesnaketimer->stop();
    emit ChengeTextSignalsScore("Game Over! Score: " + QString::number(m_score));
}