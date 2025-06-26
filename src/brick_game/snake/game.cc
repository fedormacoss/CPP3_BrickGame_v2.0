#include "./game.h"
#include <QDebug>
namespace s21
{
  SnakeItem::SnakeItem(int x, int y) : m_x(x), m_y(y) {}

  Snake::Snake()
  {
    m_snakebeginesize = 4;
    for (int i = 0; i < m_snakebeginesize; i++)
    {
      m_snakebody.insert(0, new SnakeItem(i, 0));
    }
    m_snakedirection = snakedirection::right;
  }

  Game::Game(QWidget *parent)
      : QWidget(parent),
        m_widht(0),
        m_height(0),
        m_snakeitemsize(10),
        m_snake(nullptr),
        m_food(nullptr),
        m_movesnaketimer(nullptr),
        m_ispause(false),
        m_isgmaeover(false),
        m_ismoweblok(false),
        m_score(0),
        m_fillsize_x(0),
        m_fillsize_y(0),
        m_isAccelerated(false)
  {
    startnewgame();
  }
  Game::~Game()
  {
    if (m_snake)
    {
      for (SnakeItem *item : m_snake->m_snakebody)
      {
        delete item;
      }
      delete m_snake;
    }
    delete m_food;
    delete m_movesnaketimer;
  }
  Snake::~Snake() {}

  void Game::startnewgame()
  {
    if (m_snake)
      delete m_snake;
    if (m_food)
      delete m_food;
    if (m_movesnaketimer)
      delete m_movesnaketimer;

    if (m_widht <= 0 || m_height <= 0)
    {
      return;
    }

    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;
    m_ispause = false;
    m_isgmaeover = false;
    m_ismoweblok = false;
     m_isAccelerated = false;
    m_level = 1;
    m_snake = new Snake();
    m_food = new SnakeItem(10, 10);

    m_movesnaketimer = new QTimer(this);
    connect(m_movesnaketimer, &QTimer::timeout, this, &Game::movesnakeslot);
    m_movesnaketimer->start(100);

    createfood();
    m_high_score = set_high();

    m_score = 0;
  }
  int Game::set_high()
  {
    int score_m = 0;
    std::ifstream inFile("score_snake.txt");
    if (inFile)
    {
      inFile >> score_m;
      if (inFile.fail())
        score_m = 0;
    }

    return score_m;
  }
  void Game::handleKeyRelease(QKeyEvent* event) {
    if (event->key() == Qt::Key_Space && m_isAccelerated) {
        m_isAccelerated = false;
        // Возвращаем нормальную скорость
        m_movesnaketimer->setInterval(100 - (m_level - 1) * 10);
    }
}
  void Game::stopGame()
  {
    if (m_movesnaketimer && m_movesnaketimer->isActive())
    {
      m_movesnaketimer->stop();
    }
  }
  void Game::set_width(int widht) { m_widht = widht; }

  void Game::set_height(int height) { m_height = height; }

  void Game::handleKeyPress(QKeyEvent *event)
  {
    if (!m_snake)
      return; // Защита

    if (event->key() == Qt::Key_P)
    {
      if (m_isgmaeover)
      {
        startnewgame();
        return;
      }
      m_ispause = !m_ispause;
      setgamestatus();
    }
    else if ((event->key() == Qt::Key_Enter ||
              event->key() == Qt::Key_Return))
    {
      emit requestGameMenu();
      return;
    }
    if (m_ispause || m_isgmaeover)
      return;
    if (m_ismoweblok)
    {
      return;
    }

    switch (event->key())
    {
    case Qt::Key_Space:
      if (!m_ispause && !m_isgmaeover)
      {
        m_movesnaketimer->setInterval(50); 
        m_isAccelerated=true;
      }
      break;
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
    case Qt::Key_Escape:
      gameover();
      break;
    }
    m_ismoweblok = true;
    emit needRepaint();
  }

  void Game::setgamestatus()
  {
    if (m_ispause)
    {
      if (m_movesnaketimer)
        m_movesnaketimer->stop();
    }
    else
    {
      if (m_movesnaketimer)
        m_movesnaketimer->start(100);
    }
  }

  void Game::movesnakeslot()
  {

    emit ChengeTextSignalsHighScore(m_high_score);
    if (!m_snake || m_snake->m_snakebody.isEmpty())
      return;

    m_fillsize_x = m_widht / m_snakeitemsize;
    m_fillsize_y = m_height / m_snakeitemsize;

    SnakeItem *head = m_snake->m_snakebody[0];
    SnakeItem *newsnakeitem = nullptr;

    switch (m_snake->m_snakedirection)
    {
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
    if (!newsnakeitem)
    {
      newsnakeitem = new SnakeItem(head->m_x, head->m_y);
    }
    // Обработка границ
    if (newsnakeitem->m_x >= m_fillsize_x)
      newsnakeitem->m_x = 0;
    else if (newsnakeitem->m_x < 0)
      newsnakeitem->m_x = m_fillsize_x - 1;
    if (newsnakeitem->m_y >= m_fillsize_y)
      newsnakeitem->m_y = 0;
    else if (newsnakeitem->m_y < 0)
      newsnakeitem->m_y = m_fillsize_y - 1;

    // Проверка съедания еды
    if (head->m_x == m_food->m_x && head->m_y == m_food->m_y)
    {
      m_score++;
      createfood();
      change_level();
      if (set_high() < m_score)
      {
        write_score();
        m_high_score = set_high();
      }
      emit ChengeTextSignalsScore(m_score);
    }
    else
    {
      delete m_snake->m_snakebody.takeLast();
    }

    // Проверка столкновения с собой
    for (SnakeItem *item : m_snake->m_snakebody)
    {
      if (newsnakeitem->m_x == item->m_x && newsnakeitem->m_y == item->m_y)
      {
        gameover();
        break;
      }
    }

    if (!m_isgmaeover)
    {
      m_snake->m_snakebody.prepend(newsnakeitem);
    }
    else
    {
      delete newsnakeitem;
    }
    m_ismoweblok = false;
    emit needRepaint();
  }

  void Game::createfood()
  {
    if (m_food)
    {
      delete m_food;
      m_food = nullptr;
    }
    if (!m_food)
      m_food = new SnakeItem(0, 0);

    do
    {
      m_food->m_x = QRandomGenerator::global()->bounded(0, m_fillsize_x);
      m_food->m_y = QRandomGenerator::global()->bounded(0, m_fillsize_y);

      bool collision = false;
      for (SnakeItem *item : m_snake->m_snakebody)
      {
        if (m_food->m_x == item->m_x && m_food->m_y == item->m_y)
        {
          collision = true;
          break;
        }
      }
      if (!collision)
        break;
    } while (true);
  }
  void Game::write_score()
  {
    int highScore = 0;

    std::ifstream inFile("score_snake.txt");
    if (inFile)
    {
      if (!(inFile >> highScore))
      {
        highScore = 0;
      }
      inFile.close();
    }

    if (m_score > highScore)
    {
      std::ofstream outFile("score_snake.txt");
      if (outFile)
      {
        outFile << this->m_score;
      }
    }
  }

  void Game::gameover()
  {
    write_score();
    m_isgmaeover = true;
    if (m_movesnaketimer)
      m_movesnaketimer->stop();
    emit ChengeTextSignalsScore(m_score);
  }
  void Game::change_level()
  {
    if (m_score == 200)
    {
      gameover();
    }
    if (m_score % 5 == 0 && m_level < 10)
    {
      m_level++;
      int newInterval = 100 - (m_level - 1) * 10;
      if (!m_isAccelerated) {
            m_movesnaketimer->setInterval(newInterval);
        }
      m_movesnaketimer->stop();
      m_movesnaketimer->start(newInterval);
      emit levelChanged(m_level);
    }
  }

  // gets
  void Game::simulateKeyPress(Qt::Key key)
  {
    handleKeyPress(new QKeyEvent(QEvent::KeyPress, key, Qt::NoModifier));
  }

  void Game::moveSnake()
  {
    movesnakeslot();
  }

  void Game::setFoodPosition(int x, int y)
  {
    m_food->m_x = x;
    m_food->m_y = y;
  }

  void Game::addSnakeBodyPart(int x, int y)
  {
    m_snake->m_snakebody.append(new SnakeItem(x, y));
  }
  int Game::getMoveInterval() const
  {
    return m_movesnaketimer->interval();
  }
}
