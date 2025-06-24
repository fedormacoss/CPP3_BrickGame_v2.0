// test/test_main.cpp
#include <QApplication>
#include <gtest/gtest.h>

int main(int argc, char** argv) {
    // Создаем QApplication перед запуском тестов
    QApplication app(argc, argv);
    
    // Инициализируем Google Test
    ::testing::InitGoogleTest(&argc, argv);
    
    // Запускаем тесты
    return RUN_ALL_TESTS();
}