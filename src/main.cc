#include <QApplication>
#include <iostream>
#include "./gui/desktop/mainwindow.h"
#include "./gui/cli/snake_Console.h"
#include "./gui/cli/tetris_console.h"

// int main(int argc, char *argv[]) {
//   QApplication a(argc, argv);
//   MainWindow w;
//   w.show();
//   return a.exec();
// }

void showMenu()
{
  system("clear");
  std::cout << "===== Game Launcher =====\n";
  std::cout << "1. Snake (Console)\n";
  std::cout << "2. Tetris (Console)\n";
  std::cout << "3. game qt\n";

  std::cout << "Enter your choice: ";
}

int main(int argc, char *argv[])
{
  int choice = 0;

  // Проверка аргументов командной строки
  if (argc > 1)
  {
    std::string arg = argv[1];
    if (arg == "--qt")
    {
      // Запуск Qt-версии
      return system("./snake_qt");
    }
    else if (arg == "--console")
    {
      // Показать меню выбора игры для консоли
      showMenu();
      std::cin >> choice;
    }
  }
  else
  {
    // Интерактивное меню
    showMenu();
    std::cin >> choice;
  }

  switch (choice)
  {
  case 1:
  {
    QApplication app(argc, argv);
    ConsoleSnakeAdapter game(300, 150);
    game.run();
    return 0;
  }
  case 2:
  {
    ConsoleTetrisAdapter tetrisGame;
    tetrisGame.run();
    break;
  }
  case 3:
  {
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
    break;
  }

  case 4:
    break;
  default:
    std::cout << "Invalid choice!" << std::endl;
  }

  return 0;
}