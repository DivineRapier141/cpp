#include "task2.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

double SimplePolygon::_cross(Point a, Point b, Point c) {
    // Векторний добуток (AB x AC) для визначення орієнтації трійки точок
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool SimplePolygon::_intersect(Point a, Point b, Point c, Point d) {
    const double d1 = _cross(c, d, a);
    const double d2 = _cross(c, d, b);
    const double d3 = _cross(a, b, c);
    const double d4 = _cross(a, b, d);
    // Строгий перетин двох відрізків навхрест
    if (((d1 > Eps && d2 < -Eps) || (d1 < -Eps && d2 > Eps)) &&
        ((d3 > Eps && d4 < -Eps) || (d3 < -Eps && d4 > Eps))) {
        return true;
    }
    // Перевірка граничних дотиків
    auto onBox = [](Point p, Point q, Point r) {
        return r.x >= std::min(p.x, q.x) - Eps && r.x <= std::max(p.x, q.x) + Eps &&
               r.y >= std::min(p.y, q.y) - Eps && r.y <= std::max(p.y, q.y) + Eps;
    };

    return (std::abs(d1) <= Eps && onBox(c, d, a)) ||
           (std::abs(d2) <= Eps && onBox(c, d, b)) ||
           (std::abs(d3) <= Eps && onBox(a, b, c)) ||
           (std::abs(d4) <= Eps && onBox(a, b, d));
}

double SimplePolygon::_signedArea(const std::vector<Point>& vertices) {
    // Обчислення орієнтованої площі
    double sum = 0.0;
    const std::size_t n = vertices.size();
    for (std::size_t i = 0; i < n; ++i) {
        const Point& current = vertices[i];
        const Point& next = vertices[(i + 1) % n];
        sum += current.x * next.y - next.x * current.y;
    }
    return 0.5 * sum;
}

void SimplePolygon::_validateVertices(const std::vector<Point>& vertices) {
    const std::size_t n = vertices.size();
    if (n < 3) {
        throw std::invalid_argument("Багатокутник повинен мати щонайменше 3 вершини");
    }

    for (const Point& p : vertices) {
        if (!std::isfinite(p.x) || !std::isfinite(p.y)) {
            throw std::invalid_argument("Координати вершин повинні бути скінченними числами");
        }
    }

    if (std::abs(_signedArea(vertices)) <= Eps) {
        throw std::invalid_argument("Площа багатокутника повинна бути строго додатною");
    }
    // Перевірка відсутності самоперетинів між несусідніми сторонами
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 2; j < n; ++j) {
            if (i == 0 && j == n - 1) {
                continue;   // Перша та остання сторони є сусідніми
            }
            if (_intersect(vertices[i], vertices[(i + 1) % n],
                           vertices[j], vertices[(j + 1) % n])) {
                throw std::invalid_argument("Сторони багатокутника не повинні перетинатися");
            }
        }
    }
}

std::string SimplePolygon::_formatDouble(double value) {
    std::string s = std::to_string(value);
    while (s.back() == '0') {
        s.pop_back();
    }
    if (s.back() == '.') {
        s.pop_back();
    }
    return s;
}

SimplePolygon::SimplePolygon(const std::vector<Point>& vertices) {
    setVertices(vertices);
}

std::size_t SimplePolygon::sideCount() const {
    return _vertices.size();
}

void SimplePolygon::setVertices(const std::vector<Point>& vertices) {
    _validateVertices(vertices);
    _vertices = vertices;
}

double SimplePolygon::operator[](std::size_t index) const {
    if (index >= _vertices.size()) {
        throw std::out_of_range("Індекс сторони виходить за межі");
    }
    const Point& a = _vertices[index];
    const Point& b = _vertices[(index + 1) % _vertices.size()];
    return std::hypot(b.x - a.x, b.y - a.y);
}

double SimplePolygon::perimeter() const {
    double total = 0.0;
    for (std::size_t i = 0; i < _vertices.size(); ++i) {
        total += (*this)[i];
    }
    return total;
}

double SimplePolygon::area() const {
    return std::abs(_signedArea(_vertices));
}

std::string SimplePolygon::toString() const {
    std::string result = "SimplePolygon[";
    for (std::size_t i = 0; i < _vertices.size(); ++i) {
        if (i != 0) {
            result += ", ";
        }
        result += "(" + _formatDouble(_vertices[i].x) + "; " +
                  _formatDouble(_vertices[i].y) + ")";
    }
    result += "]";
    return result;
}

std::ostream& operator<<(std::ostream& out, const SimplePolygon& polygon) {
    out << polygon.toString();
    return out;
}

std::istream& operator>>(std::istream& in, SimplePolygon& polygon) {
    std::size_t count = 0;
    if (!(in >> count)) {
        return in;
    }

    std::vector<Point> buffer;
    buffer.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        Point p{};
        if (!(in >> p.x >> p.y)) {
            return in;
        }
        buffer.push_back(p);
    }

    polygon.setVertices(buffer);    // Перевіряємо весь введений набір перед присвоєнням
    return in;
}