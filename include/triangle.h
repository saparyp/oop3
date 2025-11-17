#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "figure.h"
#include <vector>

class Triangle : public Figure {
private:
    std::vector<std::pair<double, double>> vertices;
    
public:
    Triangle();
    Triangle(const std::vector<std::pair<double, double>>& points);
    Triangle(const Triangle& other); // добавление copy-конструктор
    
    double area() const override;
    std::pair<double, double> center() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    
    bool operator==(const Figure& other) const override;
    Triangle* clone() const override;
    
    Triangle& operator=(const Triangle& other);
    Triangle& operator=(Triangle&& other) noexcept;
};

#endif