#include "task1.hpp"

#include <chrono>
#include <iostream>
#include <stdexcept>

int main() {
    using namespace std::chrono;
    // 1. Звичайні дані та перевірка методів читання й зміни
    TMan person{
        "Олександр Петрецький",
        year_month_day{year{2007}, month{6}, day{15}},
        Gender::Male
    };
    const year_month_day checkDate{year{2026}, month{11}, day{28}};

    std::cout << "Створено: " << person.toString() << '\n';
    std::cout << "Ім'я: " << person.getName()
              << ", рік народження: " << static_cast<int>(person.getBirthDate().year())
              << ", стать: " << (person.getGender() == Gender::Male ? "Ч" : "Ж") << '\n';
    std::cout << "Вік на 28.11.2026: " << person.ageAt(checkDate)
              << " (" << person.ageGroupAt(checkDate) << ")\n";

    person.setName("Олексій Коваленко");
    person.setBirthDate(year_month_day{year{2007}, month{6}, day{16}});
    person.setGender(Gender::Male);
    std::cout << "Після коректної зміни: " << person.toString() << '\n';
    // 2. Граничні випадки та const-об'єкт
    const TMan leapYearPerson{
        "Марія Бондаренко",
        year_month_day{year{2008}, month{2}, day{29}},
        Gender::Female
    };
    std::cout << "\nКонстантний об'єкт: " << leapYearPerson.toString() << '\n';
    std::cout << "Вік 28.02.2026 (до дня народження): "
              << leapYearPerson.ageAt(year_month_day{year{2026}, month{2}, day{28}})
              << " (" << leapYearPerson.ageGroupAt(year_month_day{year{2026}, month{2}, day{28}}) << ")\n";
    std::cout << "Вік 01.03.2026 (після дня народження): "
              << leapYearPerson.ageAt(year_month_day{year{2026}, month{3}, day{1}})
              << " (" << leapYearPerson.ageGroupAt(year_month_day{year{2026}, month{3}, day{1}}) << ")\n";
    // 3. Некоректні дані та перевірка незмінності стану після відхиленої операції
    try {
        person.setName("   ");
    } catch (const std::invalid_argument& e) {
        std::cout << "\nОчікувана помилка setName: " << e.what() << '\n';
    }
    try {
        person.setBirthDate(year_month_day{year{2025}, month{2}, day{29}});
    } catch (const std::invalid_argument& e) {
        std::cout << "Очікувана помилка setBirthDate: " << e.what() << '\n';
    }
    try {
        std::cout << person.ageAt(year_month_day{year{2000}, month{1}, day{1}}) << '\n';
    } catch (const std::invalid_argument& e) {
        std::cout << "Очікувана помилка ageAt: " << e.what() << '\n';
    }
    std::cout << "Стан після відхилених операцій: " << person.toString() << '\n';

    return 0;
}