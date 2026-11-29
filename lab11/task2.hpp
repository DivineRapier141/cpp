#pragma once

#include <iostream>
#include <string>
#include <vector>
// Структура точки на площині
struct Point {
    double x{0.0};
    double y{0.0};
};

class SimplePolygon {
private:
    static constexpr double Eps = 1e-9;
    std::vector<Point> _vertices; // Сховище послідовних вершин

    static double _cross(Point a, Point b, Point c);
    static bool _intersect(Point a, Point b, Point c, Point d);
    static double _signedArea(const std::vector<Point>& vertices);
    static void _validateVertices(const std::vector<Point>& vertices);
    static std::string _formatDouble(double value);

public:
    // Конструктор перевіряє інваріант простого невиродженого багатокутника
    SimplePolygon(const std::vector<Point>& vertices);
    // Кількість сторін тільки для читання
    std::size_t sideCount() const;
    // Контрольована зміна всього набору вершин
    void setVertices(const std::vector<Point>& vertices);
    // Доступ за індексом до довжин сторін тільки для читання
    double operator[](std::size_t index) const;
    // Обчислювані характеристики тільки для читання
    double perimeter() const;
    double area() const;

    std::string toString() const;
    // Оператори потокового виведення та введення
    friend std::ostream& operator<<(std::ostream& out, const SimplePolygon& polygon);
    friend std::istream& operator>>(std::istream& in, SimplePolygon& polygon);
};