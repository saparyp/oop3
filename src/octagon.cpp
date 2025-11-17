#include "octagon.h"
#include <cmath>
#include <sstream>

Octagon::Octagon() : vertices(8) {}

Octagon::Octagon(const std::vector<std::pair<double, double>>& points) {
    if (points.size() == 8) {
        vertices = points;
    } else {
        vertices.resize(8);
    }
}

Octagon::Octagon(const Octagon& other) : vertices(other.vertices) {}

double Octagon::area() const {
    auto center_point = center();
    double total_area = 0;
    
    for (size_t i = 0; i < 8; ++i) {
        size_t next_i = (i + 1) % 8;
        double x1 = vertices[i].first, y1 = vertices[i].second;
        double x2 = vertices[next_i].first, y2 = vertices[next_i].second;
        double x3 = center_point.first, y3 = center_point.second;
        
        total_area += std::abs((x1*(y2-y3) + x2*(y3-y1) + x3*(y1-y2)) / 2.0);
    }
    
    return total_area;
}

std::pair<double, double> Octagon::center() const {
    double center_x = 0, center_y = 0;
    for (const auto& vertex : vertices) {
        center_x += vertex.first;
        center_y += vertex.second;
    }
    return {center_x / 8.0, center_y / 8.0};
}

void Octagon::print(std::ostream& os) const {
    os << "Octagon vertices: ";
    for (const auto& vertex : vertices) {
        os << "(" << vertex.first << ", " << vertex.second << ") ";
    }
}

void Octagon::read(std::istream& is) {
    vertices.clear();
    vertices.resize(8);
    
    for (int i = 0; i < 8; ++i) {
        if (!(is >> vertices[i].first >> vertices[i].second)) {
            throw std::runtime_error("Invalid input for Octagon");
        }
    }
}

bool Octagon::operator==(const Figure& other) const {
    const Octagon* otherOctagon = dynamic_cast<const Octagon*>(&other);
    if (!otherOctagon) return false;
    
    return vertices == otherOctagon->vertices;
}

Octagon* Octagon::clone() const {
    return new Octagon(*this);
}

Octagon& Octagon::operator=(const Octagon& other) {
    if (this != &other) {
        vertices = other.vertices;
    }
    return *this;
}

Octagon& Octagon::operator=(Octagon&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
    }
    return *this;
}