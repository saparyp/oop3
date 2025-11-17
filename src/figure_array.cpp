#include "figure_array.h"
#include <iostream>

void FigureArray::addFigure(std::shared_ptr<Figure> figure) {
    figures.push_back(figure);
}

void FigureArray::removeFigure(size_t index) {
    if (index < figures.size()) {
        figures.erase(figures.begin() + index);
    }
}

double FigureArray::totalArea() const {
    double total = 0;
    for (const auto& figure : figures) {
        total += figure->area();
    }
    return total;
}

void FigureArray::printAll() const {
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << i << ": " << *figures[i] << std::endl;
        auto center = figures[i]->center();
        std::cout << "Center: (" << center.first << ", " << center.second << ")" << std::endl;
        std::cout << "Area: " << figures[i]->area() << std::endl;
        std::cout << "---" << std::endl;
    }
}

size_t FigureArray::size() const {
    return figures.size();
}

std::shared_ptr<Figure> FigureArray::getFigure(size_t index) const {
    if (index < figures.size()) {
        return figures[index];
    }
    return nullptr;
}

void FigureArray::clear() {
    figures.clear();
}