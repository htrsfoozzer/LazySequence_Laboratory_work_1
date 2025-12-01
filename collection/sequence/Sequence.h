#ifndef LABA2_SEQUENCE_H
#define LABA2_SEQUENCE_H

#include <iostream>
#include <stdexcept>
#include "../Collection.h"


template<typename T>
class Sequence: public Collection<T> {
public:
    virtual T& getFirst() const = 0;

    virtual T& getLast() const = 0;

    virtual void append(const T &item) = 0;

    virtual void prepend(const T &item) = 0;

    virtual void insertAt(size_t index, const T &item) = 0;

    virtual void remove(size_t index) = 0;

    virtual Sequence<T>* getSubSequence(size_t start, size_t end) = 0;

    void concat(const Sequence<T> &other) {
        for (size_t i = 0;i<other.size(); i++) {
            append(other[i]);
        }
    }

    virtual T& get(size_t index) const = 0;

    virtual size_t size() const = 0;

    T& operator[](size_t index) const {
        return get(index);
    }

    void operator+=(const Sequence<T> &other) {
        concat(other);
    }

    void operator+=(const T &item) {
        append(item);
    }

    bool operator==(const Sequence<T> &other) const {
        if (this->size() != other.size()) return false;
        for (size_t i = 0; i < this->size();i++) {
            if (other[i] != this->get(i)) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Sequence<T> &other) const {
        return !(operator==(other));
    }

    virtual ~Sequence() {};
};

#endif //LABA2_SEQUENCE_H
