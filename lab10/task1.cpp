#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

class IntArray {
private:
    vector<int> _data;

public:
    IntArray() = default;
    explicit IntArray(size_t size, int init_val = 0) : _data(size, init_val) {}
    explicit IntArray(const vector<int>& vec) : _data(vec) {}

    size_t size() const { return _data.size(); }

    int max() const {
        if (_data.empty()) throw runtime_error("Порожній масив.");
        return *max_element(_data.begin(), _data.end());
    }

    int min() const {
        if (_data.empty()) throw runtime_error("Порожній масив.");
        return *min_element(_data.begin(), _data.end());
    }

    long long sum() const {
        long long total = 0;
        for (int x : _data) total += x;
        return total;
    }

    void sort() {
        std::sort(_data.begin(), _data.end());
    }

    IntArray operator+(const IntArray& rhs) const {
        if (_data.size() != rhs._data.size()) {
            throw invalid_argument("Різна довжина масивів.");
        }
        IntArray result(_data.size());
        for (size_t i = 0; i < _data.size(); ++i) {
            result._data[i] = _data[i] + rhs._data[i];
        }
        return result;
    }

    IntArray operator*(int scalar) const {
        IntArray result(_data.size());
        for (size_t i = 0; i < _data.size(); ++i) {
            result._data[i] = _data[i] * scalar;
        }
        return result;
    }

    int& operator[](size_t index) {
        if (index >= _data.size()) throw out_of_range("Індекс поза межами.");
        return _data[index];
    }

    const int& operator[](size_t index) const {
        if (index >= _data.size()) throw out_of_range("Індекс поза межами.");
        return _data[index];
    }
};

/* Альтернативна реалізація operator+ як дружньої функції:
   friend IntArray operator+(const IntArray& lhs, const IntArray& rhs);


   IntArray operator+(const IntArray& lhs, const IntArray& rhs) {
       if (lhs._data.size() != rhs._data.size()) throw invalid_argument("Різна довжина.");
       IntArray res(lhs._data.size());
       for (size_t i = 0; i < lhs._data.size(); ++i) res._data[i] = lhs._data[i] + rhs._data[i];
       return res;
   }
*/

int main() {
    cout << "=== 1. ЗВИЧАЙНІ ДАНІ ТА ОПЕРАЦІЇ ===\n";
    IntArray a(vector<int>{10, -5, 20, 3});
    IntArray b(vector<int>{1, 5, -10, 7});

    IntArray c = a + b;
    IntArray d = a * 3;
    cout << "Перший елемент суми (a + b)[0] = " << c[0] << "\n";
    cout << "Третій елемент добутку (a * 3)[2] = " << d[2] << "\n";
    cout << "Максимум масиву a = " << a.max() << "\n";
    cout << "Мінімум масиву a = " << a.min() << "\n";
    cout << "Сума елементів масиву a = " << a.sum() << "\n";

    a.sort();
    cout << "Перший елемент після сортування a[0] = " << a[0] << "\n";

    cout << "\n=== 2. КОПІЮВАННЯ ТА ДОСТУП ЗА ІНДЕКСОМ [] ===\n";
    IntArray copy_a = a;
    copy_a[0] = 999;
    const IntArray const_arr(vector<int>{7, 8, 9});
    cout << "Оригінал a[0] (не змінився) = " << a[0] << "\n";
    cout << "Змінена копія copy_a[0] = " << copy_a[0] << "\n";
    cout << "Читання з константного масиву const_arr[1] = " << const_arr[1] << "\n";

    cout << "\n=== 3. ГРАНИЧНІ ДАНІ ===\n";
    IntArray empty_arr;
    IntArray single_arr(1, 42);
    cout << "Сума порожнього масиву = " << empty_arr.sum() << "\n";
    cout << "Максимум масиву з одного елемента = " << single_arr.max() << "\n";
    cout << "Мінімум масиву з одного елемента = " << single_arr.min() << "\n";

    cout << "\n=== 4. ПЕРЕВІРКА НЕКОРЕКТНИХ ОПЕРАЦІЙ ===\n";
    try {
        IntArray bad_sum = a + single_arr;
    } catch (const exception& e) {
        cout << "Виняток при додаванні: " << e.what() << "\n";
    }

    try {
        int val = a[10];
        (void)val;
    } catch (const exception& e) {
        cout << "Виняток при зверненні за індексом: " << e.what() << "\n";
    }

    try {
        int m = empty_arr.max();
        (void)m;
    } catch (const exception& e) {
        cout << "Виняток при пошуку максимуму: " << e.what() << "\n";
    }

    return 0;
}
