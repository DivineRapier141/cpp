#include "task2.hpp"

#include <cmath>
#include <stdexcept>

int main() {
    // 1. Звичайні дані: прямокутник 4 x 3
    SimplePolygon rect{{{0.0, 0.0}, {4.0, 0.0}, {4.0, 3.0}, {0.0, 3.0}}};
    std::cout << "Фігура: " << rect << '\n';
    std::cout << "Периметр = " << rect.perimeter() << ", площа = " << rect.area() << '\n';
    // 2. Граничні випадки: const-об'єкт та неопуклий багатокутник
    const SimplePolygon triangle{{{0.0, 0.0}, {3.0, 0.0}, {0.0, 4.0}}};
    std::cout << "\nКонстантний трикутник: " << triangle << '\n';
    std::cout << "Сторони через const operator[]: a=" << triangle[0] << ", b=" << triangle[1] << ", c=" << triangle[2] << '\n';

    SimplePolygon concave{{{0.0, 0.0}, {4.0, 0.0}, {1.0, 1.0}, {0.0, 4.0}}};
    std::cout << "Неопуклий простий багатокутник: " << concave
              << ", площа = " << concave.area() << '\n';
    // 3. Некоректні дані та перевірка незмінності стану після відхиленої операції
    try {
        rect.setVertices({{0.0, 0.0}, {2.0, 2.0}, {2.0, 0.0}, {0.0, 2.0}});
    } catch (const std::invalid_argument& e) {
        std::cout << "\nОчікувана помилка самоперетину: " << e.what() << '\n';
    }
    try {
        rect.setVertices({{0.0, 0.0}, {4.0, 0.0}, {8.0, 0.0}, {0.0, 3.0}});
    } catch (const std::invalid_argument& e) {
        std::cout << "Очікувана помилка колінеарності: " << e.what() << '\n';
    }
    try {
        std::cout << rect[rect.sideCount()] << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "Очікувана помилка індексу сторони: " << e.what() << '\n';
    }
    try {
        SimplePolygon invalidNaN{{{0.0, 0.0}, {NAN, 1.0}, {1.0, 1.0}}};
    } catch (const std::invalid_argument& e) {
        std::cout << "Очікувана помилка NaN: " << e.what() << '\n';
    }
    std::cout << "Стан rect після всіх невдалих операцій: " << rect << '\n';
    // 4. Введення нового багатокутника зі стандартного потоку (operator>>)
    std::cout << "\nВведіть кількість вершин та координати (n x1 y1 ...): ";
    if (std::cin >> rect) {
        std::cout << "Введено: " << rect << ", периметр = " << rect.perimeter() << ", площа = " << rect.area() << '\n';
    }

    return 0;
}