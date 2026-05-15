#include <iostream>
#include <stdexcept>
#include <algorithm> 

class smart_array {
private:
    int* data;
    int capacity;
    int current_size;

public:

    smart_array(int count) : capacity(count), current_size(0) {
        if (count <= 0) throw std::runtime_error("Размер должен быть > 0");
        data = new int[capacity];
    }

    
    ~smart_array() {
        delete[] data;
    }

  
    smart_array(const smart_array& other) {
        capacity = other.capacity;
        current_size = other.current_size;
        data = new int[capacity];

        for (int i = 0; i < current_size; ++i) {
            data[i] = other.data[i];
        }
    }

   
    smart_array& operator=(const smart_array& other) {
        
        if (this == &other) {
            return *this;
        }

      
        delete[] data;

      
        capacity = other.capacity;
        current_size = other.current_size;
        data = new int[capacity];

        for (int i = 0; i < current_size; ++i) {
            data[i] = other.data[i];
        }

        return *this;
    }

    void add_element(int value) {
        if (current_size >= capacity) {
            int new_capacity = capacity * 2;
            int* new_data = new int[new_capacity];
            for (int i = 0; i < current_size; ++i) {
                new_data[i] = data[i];
            }
            delete[] data;
            data = new_data;
            capacity = new_capacity;
        }
        data[current_size++] = value;
    }

    int get_element(int index) const {
        if (index < 0 || index >= current_size) {
            throw std::out_of_range("Индекс вне границ");
        }
        return data[index];
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);

        smart_array new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);

    
        arr = new_array;

        std::cout << "Элемент из arr после присваивания: " << arr.get_element(0) << std::endl;
    }
    catch (const std::exception& ex) {
        std::cout << ex.what() << std::endl;
    }

    return 0;
}