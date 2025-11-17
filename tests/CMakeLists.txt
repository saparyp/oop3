cmake_minimum_required(VERSION 3.10)
project(FiguresTests)

# Находим GoogleTest
find_package(GTest REQUIRED)

# Включаем директории с исходным кодом
include_directories(../include)

# Создаем исполняемый файл тестов
add_executable(figures_tests
    test_figures.cpp
    ../src/figure.cpp
    ../src/triangle.cpp
    ../src/square.cpp
    ../src/octagon.cpp
    ../src/figure_array.cpp
)

# Связываем с GoogleTest
target_link_libraries(figures_tests GTest::GTest GTest::Main pthread)

# Добавляем тест в CTest
include(GoogleTest)
gtest_discover_tests(figures_tests)