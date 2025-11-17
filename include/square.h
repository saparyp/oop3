#ifndef SQUARE_H
#define SQUARE_H

#include "figure.h"
#include <vector>

class Square : public Figure {
private:
    std::vector<std::pair<double, double>> vertices;
    
public:
    Square();
    Square(const std::vector<std::pair<double, double>>& points);
    Square(const Square& other);
    
    double area() const override;
    std::pair<double, double> center() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    
    bool operator==(const Figure& other) const override;
    Square* clone() const override;
    
    Square& operator=(const Square& other);
    Square& operator=(Square&& other) noexcept;
};

#endif