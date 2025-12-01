#ifndef LABA2_LISTSEQUENCE_H
#define LABA2_LISTSEQUENCE_H

#include "Sequence.h"
#include "../list/List.h"
#include "../../utils/exceptions/Exception.h"
#include "../iterator/ListIterator.h"

template<typename T>
class ListSequence : public Sequence<T> {
private:
    List<T> *list;
public:
    ListSequence() {
        list = new List<T>();
    }

    ListSequence(std::initializer_list<T> items) {
        list = new List<T>();
        for (const T &item: items) {
            list->append(item);
        }
    }

    ListSequence(Sequence<T> *other) {
        list = new List<T>();
        for (size_t i = 0; i < other->size(); i++) {
            list->append(other->get(i));
        }
    }

    ListSequence(T *items, size_t count) {
        list = new List<T>();
        for (int i = 0; i < count; i++) {
            list->append(items[i]);
        }
    }

    ListSequence(const ListSequence &other) {
        list = new List<T>(*other.list);
    }

    ListSequence &operator=(const ListSequence &other) {
        delete list;
        list = new List<T>(*other.list);
        return *this;
    }

    T &getFirst() const override {
        return list->get(0);
    }

    T &getLast() const override {
        return list->get(list->size() - 1);
    }

    T &get(size_t index) const override {
        return list->get(index);
    }

    ListSequence<T>* getSubSequence(size_t start, size_t end) override {
        if (start > end) {
            throw Exception("Start can't be bigger than end");
        }
        if (end >= size()) {
            throw IndexOutOfRangeException();
        }

        auto result = new ListSequence<T>();
        for (size_t i = start; i <= end; i++) {
            result->append(get(i));
        }
        return result;
    }

    size_t size() const override {
        return list->size();
    }

    void append(const T &item) override {
        list->append(item);
    }

    void prepend(const T &item) override {
        list->prepend(item);
    }

    void insertAt(size_t index, const T &item) override {
        if (index > list->size()) {
            throw IndexOutOfRangeException();
        }
        list->insert(index, item);
    }

    void remove(size_t index) override {
        if (index >= list->size()) {
            throw IndexOutOfRangeException();
        }
        list->remove(index);
    }

    ListIterator<T> begin() const {
        return list->begin();
    }

    ListIterator<T> end() const {
        return list->end();
    }

    ~ListSequence() {
    }
};


#endif //LABA2_LISTSEQUENCE_H