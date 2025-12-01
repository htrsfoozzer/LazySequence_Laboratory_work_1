#ifndef LABA2_ARRAYITERATOR_H
#define LABA2_ARRAYITERATOR_H

template<typename T>
class ArrayIterator {
private:
    T *current;

public:
    ArrayIterator(T* ptr) : current(ptr) {}

    ArrayIterator(const ArrayIterator& other) : current(other.current) {}

    T& getCurrent() const {
        return *current;
    }

    ArrayIterator& next() {
        ++current;
        return *this;
    }

    bool operator!=(const ArrayIterator& other) const {
        return current != other.current;
    }

    bool operator==(const ArrayIterator& other) const {
        return current == other.current;
    }

    T& operator*() const {
        return getCurrent();
    }

    ArrayIterator& operator++() {
        return next();
    }
};

#endif //LABA2_ARRAYITERATOR_H
