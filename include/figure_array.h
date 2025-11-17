#ifndef FIGURE_ARRAY_H
#define FIGURE_ARRAY_H

#include "figure.h"
#include <memory>
#include <vector>

class FigureArray {
private:
    std::vector<std::shared_ptr<Figure>> figures;
    
public:
    void addFigure(std::shared_ptr<Figure> figure);
    void removeFigure(size_t index);
    double totalArea() const;
    void printAll() const;
    size_t size() const;
    std::shared_ptr<Figure> getFigure(size_t index) const;
    void clear();
};

#endif