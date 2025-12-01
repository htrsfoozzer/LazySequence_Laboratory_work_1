#ifndef UI_FUNCTIONAL_H
#define UI_FUNCTIONAL_H

#include "Sequence.h"
#include "ArraySequence.h"
#include "ListSequence.h"

namespace sequenceUtil {
    template<typename T, typename R>
    ArraySequence<R> map(ArraySequence<T>& sequence, R (*transform)(T)) {
        ArraySequence<R> result;
        for (auto& item : sequence) {
            result.append(transform(item));
        }
        return result;
    }

    template<typename T>
    T reduce(ArraySequence<T>& sequence, T (*func)(T, T), T initial) {
        T accumulator = initial;
        for (auto& item : sequence) {
            accumulator = func(item, accumulator);
        }
        return accumulator;
    }

    template<typename T>
    ArraySequence<T> filter(ArraySequence<T>& sequence, bool (*predicate)(T)) {
        ArraySequence<T> result;
        for (auto& item : sequence) {
            if (predicate(item)) {
                result.append(item);
            }
        }
        return result;
    }

    template<typename T>
    T sum(ArraySequence<T>& sequence) {
        return reduce(sequence, [](T a, T b) { return a + b; }, T());
    }

    template<typename T, typename R>
    ListSequence<R> map(ListSequence<T>& sequence, R (*transform)(T)) {
        ListSequence<R> result;
        for (auto& item : sequence) {
            result.append(transform(item));
        }
        return result;
    }

    template<typename T>
    T reduce(ListSequence<T>& sequence, T (*func)(T, T), T initial) {
        T accumulator = initial;
        for (auto& item : sequence) {
            accumulator = func(item, accumulator);
        }
        return accumulator;
    }

    template<typename T>
    ListSequence<T> filter(ListSequence<T>& sequence, bool (*predicate)(T)) {
        ListSequence<T> result;
        for (auto& item : sequence) {
            if (predicate(item)) {
                result.append(item);
            }
        }
        return result;
    }

    template<typename T>
    T sum(ListSequence<T>& sequence) {
        return reduce(sequence, [](T a, T b) { return a + b; }, T());
    }

    template<typename T, typename R>
    ArraySequence<R> mapIndexed(ArraySequence<T>& sequence, R (*transform)(T, size_t)) {
        ArraySequence<R> result;
        for (size_t i = 0;i< sequence.size();i++) {
            auto item = sequence.get(i);
            result.append(transform(item, i));
        }
        return result;
    }
}

#endif //UI_FUNCTIONAL_H
