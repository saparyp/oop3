#ifndef OCTAGON_H
#define OCTAGON_H

#include "figure.h"
#include <vector>

class Octagon : public Figure {
private:
    std::vector<std::pair<double, double>> vertices;
    
public:
    Octagon();
    Octagon(const std::vector<std::pair<double, double>>& points);
    Octagon(const Octagon& other);
    
    double area() const override;
    std::pair<double, double> center() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    
    bool operator==(const Figure& other) const override;
    Octagon* clone() const override;
    
    Octagon& operator=(const Octagon& other);
    Octagon& operator=(Octagon&& other) noexcept;
};

#endif