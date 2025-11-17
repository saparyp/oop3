#include <gtest/gtest.h>
#include <sstream>
#include <memory>
#include "figure.h"
#include "triangle.h"
#include "square.h"
#include "octagon.h"
#include "figure_array.h"

// тесты для Triangle
class TriangleTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::vector<std::pair<double, double>> points = {
            {0, 0}, {1, 0}, {0.5, 0.866}
        };
        triangle = std::make_shared<Triangle>(points);
    }

    std::shared_ptr<Triangle> triangle;
};

TEST_F(TriangleTest, AreaCalculation) {
    // Площадь равностороннего треугольника со стороной 1
    EXPECT_NEAR(triangle->area(), 0.433, 0.001);
}

TEST_F(TriangleTest, CenterCalculation) {
    auto center = triangle->center();
    EXPECT_NEAR(center.first, 0.5, 0.001);
    EXPECT_NEAR(center.second, 0.288667, 0.001);
}

TEST_F(TriangleTest, InputOutput) {
    std::stringstream ss;
    ss << "0 0 3 0 0 4"; // Прямоугольный треугольник 3-4-5
    
    Triangle t;
    t.read(ss);
    
    EXPECT_NEAR(t.area(), 6.0, 0.001);
    
    std::stringstream output;
    t.print(output);
    EXPECT_FALSE(output.str().empty());
}

TEST_F(TriangleTest, CloneAndEquality) {
    auto cloned = triangle->clone();
    EXPECT_TRUE(*triangle == *cloned);
    EXPECT_NEAR(cloned->area(), triangle->area(), 0.001);
    delete cloned;
}

TEST_F(TriangleTest, CopyAndMove) {
    // Тест копирования
    Triangle copy(*triangle);
    EXPECT_TRUE(copy == *triangle);
    
    // Тест перемещения
    Triangle moved(std::move(copy));
    EXPECT_TRUE(moved == *triangle);
}

// Тесты для Square
class SquareTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Квадрат 2x2
        std::vector<std::pair<double, double>> points = {
            {0, 0}, {2, 0}, {2, 2}, {0, 2}
        };
        square = std::make_shared<Square>(points);
    }

    std::shared_ptr<Square> square;
};

TEST_F(SquareTest, AreaCalculation) {
    EXPECT_NEAR(square->area(), 4.0, 0.001);
}

TEST_F(SquareTest, CenterCalculation) {
    auto center = square->center();
    EXPECT_NEAR(center.first, 1.0, 0.001);
    EXPECT_NEAR(center.second, 1.0, 0.001);
}

TEST_F(SquareTest, InputOutput) {
    std::stringstream ss;
    ss << "0 0 1 0 1 1 0 1"; // Квадрат 1x1
    
    Square s;
    s.read(ss);
    
    EXPECT_NEAR(s.area(), 1.0, 0.001);
    
    std::stringstream output;
    s.print(output);
    EXPECT_FALSE(output.str().empty());
}

TEST_F(SquareTest, CloneAndEquality) {
    auto cloned = square->clone();
    EXPECT_TRUE(*square == *cloned);
    EXPECT_NEAR(cloned->area(), square->area(), 0.001);
    delete cloned;
}

// Тесты для Octagon
class OctagonTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Правильный восьмиугольник с радиусом 1
        std::vector<std::pair<double, double>> points = {
            {1, 0},
            {0.707, 0.707},
            {0, 1},
            {-0.707, 0.707},
            {-1, 0},
            {-0.707, -0.707},
            {0, -1},
            {0.707, -0.707}
        };
        octagon = std::make_shared<Octagon>(points);
    }

    std::shared_ptr<Octagon> octagon;
};

TEST_F(OctagonTest, AreaCalculation) {
    // Площадь правильного восьмиугольника с радиусом 1
    // Формула: 2 * √2 * R² = 2 * 1.414 * 1 ≈ 2.828
    EXPECT_NEAR(octagon->area(), 2.828, 0.1);
}

TEST_F(OctagonTest, CenterCalculation) {
    auto center = octagon->center();
    EXPECT_NEAR(center.first, 0.0, 0.001);
    EXPECT_NEAR(center.second, 0.0, 0.001);
}

TEST_F(OctagonTest, InputOutput) {
    std::stringstream ss;
    // Простой восьмиугольник (не обязательно правильный)
    ss << "0 1 1 1 2 0 1 -1 0 -1 -1 -1 -2 0 -1 1";
    
    Octagon o;
    o.read(ss);
    
    std::stringstream output;
    o.print(output);
    EXPECT_FALSE(output.str().empty());
}

TEST_F(OctagonTest, CloneAndEquality) {
    auto cloned = octagon->clone();
    EXPECT_TRUE(*octagon == *cloned);
    EXPECT_NEAR(cloned->area(), octagon->area(), 0.001);
    delete cloned;
}

// Тесты для FigureArray
class FigureArrayTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Создаем тестовые фигуры
        std::vector<std::pair<double, double>> triangle_points = {
            {0, 0}, {1, 0}, {0.5, 0.866}
        };
        auto triangle = std::make_shared<Triangle>(triangle_points);
        
        std::vector<std::pair<double, double>> square_points = {
            {0, 0}, {2, 0}, {2, 2}, {0, 2}
        };
        auto square = std::make_shared<Square>(square_points);
        
        array.addFigure(triangle);
        array.addFigure(square);
    }

    FigureArray array;
};

TEST_F(FigureArrayTest, AddAndRemoveFigures) {
    EXPECT_EQ(array.size(), 2);
    
    array.removeFigure(0);
    EXPECT_EQ(array.size(), 1);
    
    array.removeFigure(0);
    EXPECT_EQ(array.size(), 0);
}

TEST_F(FigureArrayTest, TotalAreaCalculation) {
    double total = array.totalArea();
    // Площадь треугольника ~0.433 + площадь квадрата 4.0 = ~4.433
    EXPECT_NEAR(total, 4.433, 0.1);
}

TEST_F(FigureArrayTest, GetFigure) {
    auto figure = array.getFigure(0);
    EXPECT_NE(figure, nullptr);
    EXPECT_NEAR(figure->area(), 0.433, 0.001);
    
    auto invalid_figure = array.getFigure(10);
    EXPECT_EQ(invalid_figure, nullptr);
}

TEST_F(FigureArrayTest, ClearArray) {
    array.clear();
    EXPECT_EQ(array.size(), 0);
    EXPECT_NEAR(array.totalArea(), 0.0, 0.001);
}

// Тесты операций ввода/вывода
TEST(StreamOperationsTest, TriangleStream) {
    Triangle t;
    std::stringstream input("0 0 3 0 0 4");
    std::stringstream output;
    
    input >> t;
    output << t;
    
    EXPECT_FALSE(output.str().empty());
    EXPECT_NEAR(t.area(), 6.0, 0.001);
}

TEST(StreamOperationsTest, SquareStream) {
    Square s;
    std::stringstream input("0 0 1 0 1 1 0 1");
    std::stringstream output;
    
    input >> s;
    output << s;
    
    EXPECT_FALSE(output.str().empty());
    EXPECT_NEAR(s.area(), 1.0, 0.001);
}

// Тесты оператора приведения к double (площадь)
TEST(CastOperatorTest, TriangleCast) {
    std::vector<std::pair<double, double>> points = {
        {0, 0}, {1, 0}, {0.5, 0.866}
    };
    Triangle t(points);
    
    double area = t.area();
    EXPECT_NEAR(area, 0.433, 0.001);
}

TEST(CastOperatorTest, SquareCast) {
    std::vector<std::pair<double, double>> points = {
        {0, 0}, {2, 0}, {2, 2}, {0, 2}
    };
    Square s(points);
    
    double area = s.area();
    EXPECT_NEAR(area, 4.0, 0.001);
}

// Тесты исключений
TEST(ExceptionTest, InvalidTriangleInput) {
    Triangle t;
    std::stringstream input("invalid data");
    
    EXPECT_THROW(t.read(input), std::runtime_error);
}

TEST(ExceptionTest, InvalidSquareInput) {
    Square s;
    std::stringstream input("1 2 3"); // недостаточно данных
    
    EXPECT_THROW(s.read(input), std::runtime_error);
}

TEST(ExceptionTest, InvalidOctagonInput) {
    Octagon o;
    std::stringstream input("1 2 3 4 5 6 7 8 9 10 11 12 13 14 15"); // недостаточно данных
    
    EXPECT_THROW(o.read(input), std::runtime_error);
}

// Тест полиморфизма
TEST(PolymorphismTest, FigurePointerOperations) {
    std::vector<std::pair<double, double>> triangle_points = {
        {0, 0}, {1, 0}, {0.5, 0.866}
    };
    std::vector<std::pair<double, double>> square_points = {
        {0, 0}, {2, 0}, {2, 2}, {0, 2}
    };
    
    std::shared_ptr<Figure> triangle = std::make_shared<Triangle>(triangle_points);
    std::shared_ptr<Figure> square = std::make_shared<Square>(square_points);
    
    FigureArray array;
    array.addFigure(triangle);
    array.addFigure(square);
    
    EXPECT_NEAR(array.totalArea(), 4.433, 0.1);
    
    // Проверяем, что методы работают полиморфно
    auto center1 = triangle->center();
    auto center2 = square->center();
    
    EXPECT_NEAR(center1.first, 0.5, 0.001);
    EXPECT_NEAR(center2.first, 1.0, 0.001);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}