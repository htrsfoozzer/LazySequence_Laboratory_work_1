#ifndef LABA2_COLLECTION_H
#define LABA2_COLLECTION_H

#include <iostream>
#include <stdexcept>

template<typename T>
class Collection {
public:
    virtual T& get(size_t index) const = 0;

    virtual size_t size() const = 0;

    T& operator[](size_t index) const {
        return get(index);
    }
};

template<typename T>
std::ostream& operator<<(std::ostream &os, const Collection<T> &collection) {
    os << "[";
    for (int i = 0;i < collection.size(); i++) {
        os << collection.get(i);
        if (i != collection.size() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

#endif //LABA2_COLLECTION_H
