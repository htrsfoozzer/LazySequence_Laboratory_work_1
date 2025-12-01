#ifndef LABA2_ARRAYSEQUENCE_H
#define LABA2_ARRAYSEQUENCE_H

#include <stdexcept>
#include "Sequence.h"
#include "../array/Array.h"
#include "../../utils/exceptions/Exception.h"

template<typename T>
class ArraySequence : public Sequence<T> {
private:
    Array<T> *array;
public:
    ArraySequence() {
        array = new Array<T>();
    }

    ArraySequence(std::initializer_list<T> items) {
        array = new Array<T>();
        for (const T &item : items) {
            array->append(item);
        }
    }

    ArraySequence(const Sequence<T>& other) : array(new Array<T>()) {
        for (const T& item : other) {
            array->append(item);
        }
    }

    ArraySequence(Sequence<T>&& other) noexcept : array(new Array<T>()) {
        for (const auto& item: other) {
            array->append(std::move(item));
        }
    }

    ArraySequence(const ArraySequence& other) : array(new Array<T>(*other.array)) {}

    ArraySequence(ArraySequence&& other) noexcept : array(other.array) {
        other.array = nullptr;
    }

    T& getFirst() const override {
        return array->get(0);
    }

    T& getLast() const override {
        return array->get(array->size() - 1);
    }

    T& get(size_t index) const override {
        return array->get(index);
    }

    ArraySequence<T>* getSubSequence(size_t start, size_t end) override {
        if (start > end) {
            throw Exception("Start can't be bigger than end");
        }
        if (end >= size()) {
            throw IndexOutOfRangeException();
        }

        auto result = new ArraySequence<T>();
        for (size_t i = start; i <= end; ++i) {
            result->append(get(i));
        }

        return result;
    }

    size_t size() const override {
        return array->size();
    }

    void append(const T &item) override {
        array->append(item);
    }

    void prepend(const T &item) override {
        array->prepend(item);
    }

    void insertAt(size_t index, const T &item) override {
        if (index > array->size()) {
            throw IndexOutOfRangeException();
        }
        array->insert(index, item);
    }

    void remove(size_t index) override {
        if (index >= array->size()) {
            throw IndexOutOfRangeException();
        }
        array->remove(index);
    }

    ArrayIterator<T> begin() const {
        return array->begin();
    }

    ArrayIterator<T> end() const {
        return array->end();
    }

    ~ArraySequence() {
        delete array;
    }
};


#endif