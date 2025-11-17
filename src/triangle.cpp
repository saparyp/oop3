#include "triangle.h"
#include <cmath>
#include <sstream>

Triangle::Triangle() : vertices(3) {}

Triangle::Triangle(const std::vector<std::pair<double, double>>& points) {
    if (points.size() == 3) {
        vertices = points;
    } else {
        vertices.resize(3);
    }
}

Triangle::Triangle(const Triangle& other) : vertices(other.vertices) {}

double Triangle::area() const {
    double x1 = vertices[0].first, y1 = vertices[0].second;
    double x2 = vertices[1].first, y2 = vertices[1].second;
    double x3 = vertices[2].first, y3 = vertices[2].second;
    
    return std::abs((x1*(y2-y3) + x2*(y3-y1) + x3*(y1-y2)) / 2.0);
}

std::pair<double, double> Triangle::center() const {
    double center_x = (vertices[0].first + vertices[1].first + vertices[2].first) / 3.0;
    double center_y = (vertices[0].second + vertices[1].second + vertices[2].second) / 3.0;
    return {center_x, center_y};
}

void Triangle::print(std::ostream& os) const {
    os << "Triangle vertices: ";
    for (const auto& vertex : vertices) {
        os << "(" << vertex.first << ", " << vertex.second << ") ";
    }
}

void Triangle::read(std::istream& is) {
    vertices.clear();
    vertices.resize(3);
    
    for (int i = 0; i < 3; ++i) {
        if (!(is >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Invalid input for Triangle");
        }
    }
}

bool Triangle::operator==(const Figure& other) const {
    const Triangle* otherTriangle = dynamic_cast<const Triangle*>(&other);
    if (!otherTriangle) return false;
    
    return vertices == otherTriangle->vertices;
}

Triangle* Triangle::clone() const {
    return new Triangle(*this);
}

Triangle& Triangle::operator=(const Triangle& other) {
    if (this != &other) {
        vertices = other.vertices;
    }
    return *this;
}

Triangle& Triangle::operator=(Triangle&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
    }
    return *this;
}