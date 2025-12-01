#ifndef LAZYSEQUENCE_H
#define LAZYSEQUENCE_H

#include "../collection/sequence/ListSequence.h"
#include "Ordinal.h"
#include <functional>


template<class T>
class LazySequencePiImpl {
    typedef std::function<T(Sequence<T> *)> GeneratorFunction;
    typedef std::function<void(Sequence<T> *)> BuildStep;

private:
    ListSequence<T> _initial;

    size_t prependsCount = 0; // для обработки добавленных вперед элементов
    size_t removalsCount = 0; // для обработки удаления элементов
    ListSequence<BuildStep> buildSteps;
    bool isInfinite;

    GeneratorFunction generationRule;

public:
    LazySequencePiImpl() {
        _initial = ListSequence<T>();
        isInfinite = false;
    }

    LazySequencePiImpl(T *items, size_t count) {
        _initial = ListSequence<T>(items, count);
        isInfinite = false;
    }

    LazySequencePiImpl(std::initializer_list<T> items) {
        _initial = ListSequence<T>(items);
        isInfinite = false;
    }

    LazySequencePiImpl(Sequence<T> *initial) {
        for (size_t i = 0; i < initial->size(); i++) {
            _initial.append(initial->get(i));
        }
        isInfinite = false;
    }

    LazySequencePiImpl(std::function<T(Sequence<T> *)> rule, Sequence<T> *initial) {
        for (size_t i = 0; i < initial->size(); i++) {
            _initial.append(initial->get(i));
        }
        isInfinite = true;
        generationRule = rule;
    }

    LazySequencePiImpl(const LazySequencePiImpl<T> &other) {
        _initial = other._initial;
        prependsCount = other.prependsCount;
        removalsCount = other.removalsCount;
        isInfinite = other.isInfinite;
        generationRule = other.generationRule;
        buildSteps = other.buildSteps;
    }

    T get(long index) {
        auto actualSequence = buildSequence(index + prependsCount);
        return actualSequence.get(index + prependsCount);
    }

    T getFirst() {
        return get(prependsCount);
    }

    T getLast() {
        if (!isInfinite) {
            auto actualSequence = buildSequence(getMaterializedCount() - 1);
            return actualSequence.getLast();
        }
        throw Exception("Cannot get last element of infinite sequence");
    }

    LazySequencePiImpl<T> *getSubsequence(long startIndex, long endIndex) {
        if (endIndex <= startIndex) {
            throw Exception("Invalid indices, endIndex must be greater than startIndex");
        }
        if (!isInfinite && endIndex >= getMaterializedCount()) {
            throw IndexOutOfRangeException();
        }
        auto actualSequence = buildSequence(endIndex + prependsCount);
        auto subSequence = actualSequence.getSubSequence(startIndex + prependsCount, endIndex + prependsCount + 1);
        return new LazySequencePiImpl(generationRule, subSequence);
    }

    size_t getMaterializedCount() const {
        return _initial.size() + buildSteps.size() - removalsCount * 2;
    }

    Ordinal getLength() const {
        if (isInfinite) return Ordinal();
        else return Ordinal(getMaterializedCount());
    }

    void append(const T &item) {
        buildSteps += [item](Sequence<T> *seq) {
            seq->append(item);
        };
    }

    void prepend(const T &item) {
        buildSteps += [item](Sequence<T> *seq) {
            seq->prepend(item);
        };
        prependsCount++;
    }

    void insertAt(const T &item, long index) {
        auto p = prependsCount;
        buildSteps += [item, index, p](Sequence<T> *seq) {
            seq->insertAt(index + p, item);
        };
    }

    void removeAt(long index) {
        auto p = prependsCount;
        buildSteps += [index, p](Sequence<T> *seq) {
            seq->remove(index + p);
        };
        removalsCount++;
    }

    void removeFirst() {
        removeAt(prependsCount);
    }

    void removeLast() {
        if (!isInfinite) {
            buildSteps += [](Sequence<T> *seq) {
                seq->remove(seq->size() - 1);
            };
            removalsCount++;
        }
        throw Exception("Cannot remove last element of infinite sequence");
    }

    LazySequencePiImpl<T> concat(LazySequencePiImpl<T> other) {
        if (!isInfinite) {
            auto steps = this->buildSteps;
            for (auto &item: other._initial) {
                steps += [item](Sequence<T> *seq) {
                    seq->append(item);
                };
            }
            steps += other.buildSteps;

            if (other.isInfinite) {
                LazySequencePiImpl<T> concatSequence = LazySequencePiImpl();
                concatSequence.generationRule = other.generationRule;
                concatSequence.buildSteps = steps;
                concatSequence._initial = _initial;
                concatSequence.isInfinite = true;
                return concatSequence;
            } else {
                LazySequencePiImpl<T> concatSequence = LazySequencePiImpl();
                concatSequence.buildSteps = steps;
                concatSequence._initial = _initial;
                concatSequence.isInfinite = false;
                return concatSequence;
            }
        }
        return *this;
    }


    template<typename R>
    LazySequencePiImpl<R> map(std::function<R(T)> transform) {
        ListSequence<R> transformedInitial = ListSequence<R>();

        auto actualSequence = buildSequence(getMaterializedCount() - 1);
        for (auto &item: actualSequence) {
            auto transformedItem = transform(item);
            transformedInitial.append(transformedItem);
        }

        auto transformedSequence = LazySequencePiImpl(&transformedInitial);
        return transformedSequence;
    }

    template<typename R>
    R reduce(R initial, std::function<R(R, T)> accumulator) {
        if (isInfinite) {
            throw Exception("Cannot reduce infinite sequence");
        }

        R result = initial;
        auto actualSequence = buildSequence(getMaterializedCount() - 1);

        for (size_t i = 0; i < actualSequence.size(); i++) {
            result = accumulator(result, actualSequence.get(i));
        }

        return result;
    }

    LazySequencePiImpl<T> filter(std::function<bool(T)> predicate) {
        ListSequence<T> filteredInitial = buildSequence(getMaterializedCount() - 1);
        int i = 0;
        while (i < filteredInitial.size()) {
            if (!predicate(filteredInitial.get(i))) {
                filteredInitial.remove(i);
            } else {
                i++;
            }
        }

        auto result = LazySequencePiImpl(generationRule, &filteredInitial);
        return result;
    }

    bool getIsFinite() const { return !isInfinite; }

private:
    ListSequence<T> buildSequence(long index) {
        if (!isInfinite && index >= getMaterializedCount()) {
            throw IndexOutOfRangeException();
        }

        auto rule = generationRule;
        while (index >= getMaterializedCount()) {
            buildSteps.append([rule](Sequence<T> *seq) {
                auto result = rule(seq);
                seq->append(result);
            });
        }

        ListSequence<T> actualSequence = _initial;
        for (auto step: buildSteps) {
            step(&actualSequence);
        }
        return actualSequence;
    }
};

#endif