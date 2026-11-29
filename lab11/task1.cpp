#include "task1.hpp"

#include <stdexcept>

bool TMan::_isSpace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\f' || ch == '\v';
}

void TMan::_validateName(const std::string& name) {
    bool hasNonSpace = false;
    for (char ch : name) {
        if (!_isSpace(ch)) {
            hasNonSpace = true;
            break;
        }
    }
    if (!hasNonSpace) {
        throw std::invalid_argument("Ім'я повинно містити хоча б один непробільний символ");
    }
}

void TMan::_validateDate(std::chrono::year_month_day date) {
    // Перевірка існування дати
    if (!date.ok() || date.year() < std::chrono::year{1900}) {
        throw std::invalid_argument("Некоректна календарна дата або рік менший за 1900");
    }
}

TMan::TMan(const std::string& name, std::chrono::year_month_day birthDate, Gender gender)
    : _name{name}, _birthDate{birthDate}, _gender{gender} {
    _validateName(_name);
    _validateDate(_birthDate);
}

const std::string& TMan::getName() const {
    return _name;
}

std::chrono::year_month_day TMan::getBirthDate() const {
    return _birthDate;
}

Gender TMan::getGender() const {
    return _gender;
}

std::string TMan::getGenderDescription() const {
    return (_gender == Gender::Male) ? "Чоловіча" : "Жіноча";
}

void TMan::setName(const std::string& name) {
    _validateName(name);
    _name = name;
}

void TMan::setBirthDate(std::chrono::year_month_day birthDate) {
    _validateDate(birthDate);
    _birthDate = birthDate;
}

void TMan::setGender(Gender gender) {
    _gender = gender;
}

int TMan::ageAt(std::chrono::year_month_day targetDate) const {
    _validateDate(targetDate);
    if (targetDate < _birthDate) {
        throw std::invalid_argument("Цільова дата не може бути ранішою за дату народження");
    }

    int years = static_cast<int>(targetDate.year()) - static_cast<int>(_birthDate.year());
    // Коригування віку, якщо день народження у році ще не настав
    if (targetDate.month() < _birthDate.month() ||
        (targetDate.month() == _birthDate.month() && targetDate.day() < _birthDate.day())) {
        --years;
    }
    return years;
}

std::string TMan::zodiacSign() const {
    const unsigned m = static_cast<unsigned>(_birthDate.month());
    const unsigned d = static_cast<unsigned>(_birthDate.day());

    if ((m == 12 && d >= 22) || (m == 1 && d <= 19)) return "Козоріг";
    if ((m == 1 && d >= 20) || (m == 2 && d <= 18)) return "Водолій";
    if ((m == 2 && d >= 19) || (m == 3 && d <= 20)) return "Риби";
    if ((m == 3 && d >= 21) || (m == 4 && d <= 19)) return "Овен";
    if ((m == 4 && d >= 20) || (m == 5 && d <= 20)) return "Телець";
    if ((m == 5 && d >= 21) || (m == 6 && d <= 20)) return "Близнюки";
    if ((m == 6 && d >= 21) || (m == 7 && d <= 22)) return "Рак";
    if ((m == 7 && d >= 23) || (m == 8 && d <= 22)) return "Лев";
    if ((m == 8 && d >= 23) || (m == 9 && d <= 22)) return "Діва";
    if ((m == 9 && d >= 23) || (m == 10 && d <= 22)) return "Терези";
    if ((m == 10 && d >= 23) || (m == 11 && d <= 21)) return "Скорпіон";
    return "Стрілець";
}

std::string TMan::ageGroupAt(std::chrono::year_month_day targetDate) const {
    const int age = ageAt(targetDate);
    if (age <= 13) return "Дитина";
    if (age <= 17) return "Підліток";
    if (age <= 59) return "Дорослий";
    return "Літня людина";
}

std::string TMan::toString() const {
    const unsigned d = static_cast<unsigned>(_birthDate.day());
    const unsigned m = static_cast<unsigned>(_birthDate.month());
    const int y = static_cast<int>(_birthDate.year());

    std::string dayStr = (d < 10 ? "0" : "") + std::to_string(d);
    std::string monthStr = (m < 10 ? "0" : "") + std::to_string(m);

    return "TMan(" + _name + ", " + dayStr + "." + monthStr + "." + std::to_string(y) +
           ", " + getGenderDescription() + ", " + zodiacSign() + ")";
}