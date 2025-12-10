#include <iostream>
#include <stdexcept>

class IntDynamicArray {
private:
    int* data_;
    std::size_t size_;

    static bool is_value_in_range(int value) {
        return value >= -100 && value <= 100;
    }

    void check_index(std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index is out of bounds");
        }
    }

public:
    // Задание 1: конструктор по размеру
    explicit IntDynamicArray(std::size_t size)
        : data_(new int[size]), size_(size) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = 0;
        }
    }

    // Задание 2: конструктор копирования (глубокое копирование)
    IntDynamicArray(const IntDynamicArray& other)
        : data_(new int[other.size_]), size_(other.size_) {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    // Деструктор
    ~IntDynamicArray() {
        delete[] data_;
    }

    // Геттер с проверкой выхода за границы
    int get(std::size_t index) const {
        check_index(index);
        return data_[index];
    }

    // Сеттер с проверками диапазона и выхода за границы
    void set(std::size_t index, int value) {
        check_index(index);
        if (!is_value_in_range(value)) {
            throw std::invalid_argument("Value must be in [-100, 100]");
        }
        data_[index] = value;
    }

    std::size_t size() const {
        return size_;
    }

    // Функция вывода всех значений массива
    void print() const {
        std::cout << "[ ";
        for (std::size_t i = 0; i < size_; ++i) {
            std::cout << data_[i] << ' ';
        }
        std::cout << ']' << std::endl;
    }

    // Задание 3: добавление значения в конец массива с расширением
    void push_back(int value) {
        if (!is_value_in_range(value)) {
            throw std::invalid_argument("Value must be in [-100, 100]");
        }

        int* new_data = new int[size_ + 1];

        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        new_data[size_] = value;

        delete[] data_;
        data_ = new_data;
        ++size_;
    }

    // Задание 4: сложение элементов массивов
    void add(const IntDynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            int right = (i < other.size_) ? other.data_[i] : 0;
            data_[i] += right;
        }
    }

    // Задание 4: вычитание элементов массивов
    void subtract(const IntDynamicArray& other) {
        for (std::size_t i = 0; i < size_; ++i) {
            int right = (i < other.size_) ? other.data_[i] : 0;
            data_[i] -= right;
        }
    }
};

int main() {
    try {
        // Пример использования

        // Задание 1
        IntDynamicArray arr1(3);
        arr1.set(0, 10);
        arr1.set(1, -5);
        arr1.set(2, 20);
        std::cout << "arr1: ";
        arr1.print();

        // Задание 2 (конструктор копирования)
        IntDynamicArray arr2 = arr1;
        std::cout << "arr2 (copy of arr1): ";
        arr2.print();

        // Задание 3 (добавление элемента)
        arr1.push_back(30);
        std::cout << "arr1 after push_back(30): ";
        arr1.print();

        // Подготовка второго массива для задания 4
        IntDynamicArray arr3(5);
        arr3.set(0, 1);
        arr3.set(1, 2);
        arr3.set(2, 3);
        arr3.set(3, 4);
        arr3.set(4, 5);

        std::cout << "arr1 before add/sub: ";
        arr1.print();
        std::cout << "arr3: ";
        arr3.print();

        // Задание 4: сложение
        arr1.add(arr3);
        std::cout << "arr1 after add(arr3): ";
        arr1.print();

        // Задание 4: вычитание
        arr1.subtract(arr3);
        std::cout << "arr1 after subtract(arr3): ";
        arr1.print();

    } catch (const std::exception& ex) {
        std::cout << "Exception: " << ex.what() << std::endl;
    }

    return 0;
    
}