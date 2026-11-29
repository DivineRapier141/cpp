#pragma once

#include <chrono>
#include <string>

enum class Gender {
    Male,
    Female
};

class TMan {
private:
    std::string _name;
    std::chrono::year_month_day _birthDate;
    Gender _gender;

    static bool _isSpace(char ch);
    static void _validateName(const std::string& name);
    static void _validateDate(std::chrono::year_month_day date);

public:
    // Конструктор перевіряє інваріант класу перед створенням об'єкта
    TMan(const std::string& name, std::chrono::year_month_day birthDate, Gender gender);
    // Методи читання
    const std::string& getName() const;
    std::chrono::year_month_day getBirthDate() const;
    Gender getGender() const;
    std::string getGenderDescription() const;
    // Методи контрольованої зміни
    void setName(const std::string& name);
    void setBirthDate(std::chrono::year_month_day birthDate);
    void setGender(Gender gender);
    // Обчислювані характеристики тільки для читання
    int ageAt(std::chrono::year_month_day targetDate) const;
    std::string zodiacSign() const;
    std::string ageGroupAt(std::chrono::year_month_day targetDate) const;
    
    std::string toString() const;
};