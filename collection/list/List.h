#ifndef LABA2_LIST_H
#define LABA2_LIST_H

#include "Node.h"
#include "../../utils/exceptions/IndexOutOfRangeException.h"
#include "../iterator/ListIterator.h"
#include "../Collection.h"
#include <iostream>

template<typename T>
class List: public Collection<T> {
private:
    Node<T> *_first;
    size_t _size;

    void clearList() {
        Node<T> *currentNode = _first;
        while (currentNode != nullptr) {
            Node<T> *nextNode = currentNode->next;
            delete currentNode;
            currentNode = nextNode;
        }
        _first = nullptr;
        _size = 0;
    }

public:
    List() : _first(nullptr), _size(0) {}

    List(T *rawList, size_t size) {
        _first = nullptr;
        _size = 0;
        for (size_t i = 0; i < size; i++) {
            append(rawList[i]);
        }
    }

    List(const List &other) {
        _first = nullptr;
        _size = 0;
        for (size_t i = 0; i < other.size(); i++) {
            append(other.get(i));
        }
    }

    List(const std::initializer_list<T> items) {
        _first = nullptr;
        _size = 0;
        for (auto item : items) {
            append(item);
        }
    }

    List &operator=(const List &other) {
        if (this == &other) return *this;

        List temp(other);
        clearList();
        std::swap(_first, temp._first);
        std::swap(_size, temp._size);
        return *this;
    }

    ListIterator<T> begin() const {
        return ListIterator<T>(_first);
    }

    ListIterator<T> end() const {
        return ListIterator<T>(nullptr);
    }

    T &get(size_t index) const {
        if (index >= _size) throw IndexOutOfRangeException();

        Node<T> *currentNode = _first;
        for (size_t i = 0; i < index; i++) {
            currentNode = currentNode->next;
            if (currentNode == nullptr) throw IndexOutOfRangeException();
        }
        return currentNode->value;
    }

    size_t size() const {
        return _size;
    }

    void append(const T &item) {
        auto *newNode = new Node<T>(item);
        if (_first == nullptr) {
            _first = newNode;
        } else {
            Node<T> *currentNode = _first;
            while (currentNode->next != nullptr) {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
        }
        _size++;
    }

    void prepend(const T &item) {
        Node<T> *newNode = new Node<T>(item, _first);
        _first = newNode;
        _size++;
    }

    void set(size_t index, const T &item) {
        if (index >= _size) throw IndexOutOfRangeException();

        Node<T> *currentNode = _first;
        for (size_t i = 0; i < index; i++) {
            currentNode = currentNode->next;
        }
        currentNode->value = item;
    }

    void remove(size_t index) {
        if (index >= _size) throw IndexOutOfRangeException();

        if (index == 0) {
            Node<T> *temp = _first;
            _first = _first->next;
            delete temp;
        } else {
            Node<T> *currentNode = _first;
            for (size_t i = 0; i < index - 1; i++) {
                currentNode = currentNode->next;
            }
            Node<T> *nodeToDelete = currentNode->next;
            currentNode->next = nodeToDelete->next;
            delete nodeToDelete;
        }
        _size--;
    }

    void insert(size_t index, const T &item) {
        if (index > _size) throw IndexOutOfRangeException();

        auto *newNode = new Node<T>(item);

        if (index == 0) {
            newNode->next = _first;
            _first = newNode;
        } else {
            Node<T> *currentNode = _first;
            for (size_t i = 0; i < index - 1; i++) {
                currentNode = currentNode->next;
            }
            newNode->next = currentNode->next;
            currentNode->next = newNode;
        }
        _size++;
    }

    List<T> *concat(List<T> &other) {
        auto *newList = new List<T>(*this);
        for (size_t i = 0; i < other.size(); ++i) {
            newList->append(other.get(i));
        }
        return newList;
    }

    ~List() {
        clearList();
    }
};

template<typename T>
std::ostream& operator<<(std::ostream &os, const List<T> &list) {
    os << "[";
    for (int i = 0;i < list.size(); i++) {
        os << list.get(i);
        if (i != list.size() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}


#endif //LABA2_LIST_H