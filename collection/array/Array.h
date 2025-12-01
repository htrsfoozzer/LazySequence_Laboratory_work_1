#ifndef LABA2_ARRAY_H
#define LABA2_ARRAY_H

#include <algorithm>
#include <iostream>
#include "../../utils/exceptions/Exception.h"
#include "../../utils/exceptions/IndexOutOfRangeException.h"
#include "../iterator/ArrayIterator.h"

template<typename T>
class Array {
private:
    size_t _size;
    size_t _capacity;
    T *_items;

    void copyRawArray(T *dest, T *src, size_t size) {
        std::copy(src, src + size, dest);
    }

    void clearArray() {
        if (_size > 0) {
            delete[] _items;
        }
        _items = nullptr;
        _size = 0;
        _capacity = 0;
    }

    void expand(size_t delta) {
        size_t newCapacity = _capacity + delta;
        T *tmp = new T[newCapacity];

        copyRawArray(tmp, _items, _size);

        delete[] _items;
        _items = tmp;
        _capacity = newCapacity;
    }

public:
    Array() : _size(0), _capacity(10), _items(new T[10]) {}

    Array(T *rawArray, size_t size) : _size(size), _capacity(size + 10), _items(new T[10]) {
        copyRawArray(_items, rawArray, size);
    }

    Array(std::initializer_list<T> data) : _size(0), _capacity(10), _items(new T[10]) {
        for (auto & item: data) {
            append(item);
        }
    }

    Array(const Array &other) : _size(other._size), _capacity(other._capacity), _items(new T[10]) {
        copyRawArray(_items, other._items, _size);
    }

    Array& operator=(const Array &other) {
        if (&other == this) return *this;

        T* temp_items = new T[other._capacity];
        copyRawArray(temp_items, other._items, other._size);

        delete[] _items;
        _items = temp_items;
        _size = other._size;
        _capacity = other._capacity;

        return *this;
    }

    T& get(size_t index) const {
        if (index >= _size) {
            throw IndexOutOfRangeException();
        }
        return _items[index];
    }

    T& operator[](size_t index) const {
        return get(index);
    }

    size_t size() const {
        return _size;
    }

    ArrayIterator<T> begin() const {
        return ArrayIterator(_items);
    }

    ArrayIterator<T> end() const {
        return ArrayIterator(_items + _size);
    }

    void set(size_t index, const T &item) {
        if (index >= _size) {
            throw IndexOutOfRangeException();
        }
        _items[index] = item;
    }

    void append(const T &item) {
        if (_size >= _capacity) {
            expand(10);
        }
        _items[_size] = item;
        _size++;
    }

    void prepend(const T &item) {
        insert(0, item);
    }

    void remove(size_t index) {
        if (index >= _size) {
            throw IndexOutOfRangeException();
        }
        for (size_t i = index; i < _size - 1; ++i) {
            _items[i] = _items[i + 1];
        }
        --_size;
    }

    void insert(size_t index, const T &item) {
        if (index > _size) {
            throw IndexOutOfRangeException();
        }

        if (_size >= _capacity) expand(10);

        for (size_t i = _size; i > index; --i) {
            _items[i] = _items[i - 1];
        }
        _items[index] = item;
        _size++;
    }

    Array<T>* concat(Array<T> &other) {
        auto* newArray = new Array<T>(*this);
        for (auto item: other) {
            newArray->append(item);
        }
        return newArray;
    }

    bool isContains(const T &item) {
        for (auto &_item: *this) {
            if (_item == item) return true;
        }
        return false;
    }

    ~Array() {
        clearArray();
    }

    bool operator==(const Array<T>& other) const {
        if (other.size() != size()) return false;
        for (int i = 0;i<size();i++) {
            if (other[i] != get(i)) return false;
        }
        return true;
    }

    bool operator!=(const Array<T>& other) const {
        if (other.size() != size()) return true;
        for (int i = 0;i<size();i++) {
            if (other[i] != get(i)) return true;
        }
        return false;
    }
};

template<typename T>
std::ostream& operator<<(std::ostream &os, const Array<T> &array) {
    os << "[";
    for (int i = 0;i < array.size(); i++) {
        os << array.get(i);
        if (i != array.size() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

#endif //LABA2_ARRAY_H