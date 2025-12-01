#ifndef LABA2_LISTITERATOR_H
#define LABA2_LISTITERATOR_H

#include "../list/Node.h"

template<typename T>
class ListIterator {
private:
    Node<T> *current;

public:
    ListIterator(Node<T>* ptr) : current(ptr) {}

    ListIterator(const ListIterator &other) : current(other.current) {}

    T& getCurrent() const {
        return current->value;
    }

    ListIterator next() {
        current = current->next;

        return *this;
    }

    bool operator!=(const ListIterator& other) const {
        return current != other.current;
    }

    bool operator==(const ListIterator& other) const {
        return current == other.current;
    }

    T& operator*() const {
        return getCurrent();
    }

    ListIterator operator++() {
        return next();
    }
};

#endif //LABA2_LISTITERATOR_H
