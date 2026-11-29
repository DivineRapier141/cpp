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
    IntArray a(vector<int>{10, -5, 20, 3});
    IntArray b(vector<int>{1, 5, -10, 7});

    IntArray c = a + b;
    IntArray d = a * 3;
    cout << "c[0] = " << c[0] << ", d[2] = " << d[2] << "\n";
    cout << "max = " << a.max() << ", min = " << a.min() << ", sum = " << a.sum() << "\n";

    a.sort();
    cout << "min after sort = " << a[0] << "\n";

    IntArray copy_a = a;
    copy_a[0] = 999;
    const IntArray const_arr(vector<int>{7, 8, 9});
    cout << "orig[0] = " << a[0] << ", copy[0] = " << copy_a[0] << ", const[1] = " << const_arr[1] << "\n";

    IntArray empty_arr;
    IntArray single_arr(1, 42);
    cout << "empty sum = " << empty_arr.sum() << ", single max = " << single_arr.max() << "\n";

    try {
        IntArray bad = a + single_arr;
    } catch (const exception& e) {
        cout << "Помилка: " << e.what() << "\n";
    }

    return 0;
}
