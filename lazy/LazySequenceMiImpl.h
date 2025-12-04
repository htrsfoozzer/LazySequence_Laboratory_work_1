#ifndef LAZYSEQUENCE_H
#define LAZYSEQUENCE_H

#include "../collection/sequence/ListSequence.h"
#include "../utils/Optional.h"
#include <functional>
#include <optional>
#include "Ordinal.h"
#include "memory"

template<typename T>
class LazySequenceMiImpl {
private:
    ListSequence<T> materialized;
    bool isInfinite;

    class Generator {
    public:
        virtual ~Generator() = default;

        virtual T getNext() = 0;

        virtual bool hasNext() const = 0;

        virtual std::unique_ptr<Generator> clone(LazySequenceMiImpl<T> *owner) const = 0;
    };

    class FunctionGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_owner;
        size_t generatorArity;
        std::function<T(ListSequence<T> &)> generatorFunction;

    public:
        FunctionGenerator(LazySequenceMiImpl<T> *owner, size_t arity,
                          std::function<T(ListSequence<T> &)> gen) {
            _owner = owner;
            generatorArity = arity;
            generatorFunction = gen;
        }

        T getNext() override {
            int size = _owner->getMaterializedCount();
            if (generatorArity > size) throw IndexOutOfRangeException();

            ListSequence<T> *items;
            auto _materialized = _owner->materialized;
            if (size > 0) {
                items = _materialized.getSubSequence(size - generatorArity, size - 1);
            }

            T result = generatorFunction(*items);
            return result;
        }

        bool hasNext() const override {
            return true;
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T> *owner) const override {
            return std::make_unique<FunctionGenerator>(owner, generatorArity, generatorFunction);
        }
    };

    class AppendGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _first;
        std::shared_ptr<LazySequenceMiImpl<T>> _second;
        size_t positionInFirst;
        size_t positionInSecond;

    public:
        AppendGenerator(const std::shared_ptr<LazySequenceMiImpl<T>> &first,
                        const std::shared_ptr<LazySequenceMiImpl<T>> &second) {
            _first = first;
            _second = second;
            positionInFirst = 0;
            positionInSecond = 0;
        }

        T getNext() override {
            Optional<T> firstValue = _first->getOptional(positionInFirst++);
            if (firstValue.hasValue()) {
                return firstValue.getValue();
            }

            return _second->get(positionInSecond++);
        }

        bool hasNext() const override {
            return _first->size() > Ordinal(positionInFirst) || _second->size() > Ordinal(positionInSecond);
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<AppendGenerator>(_first, _second);
        }
    };

    class PrependGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _first;
        std::shared_ptr<LazySequenceMiImpl<T>> _second;
        size_t positionInFirst;
        size_t positionInSecond;

    public:
        PrependGenerator(const std::shared_ptr<LazySequenceMiImpl<T>> &first,
                         const std::shared_ptr<LazySequenceMiImpl<T>> &second) {
            _first = first;
            _second = second;
            positionInFirst = 0;
            positionInSecond = 0;
        }

        T getNext() override {
            Optional<T> secondValue = _second->getOptional(positionInSecond++);
            if (secondValue.hasValue()) {
                return secondValue.getValue();
            }

            return _first->get(positionInFirst++);
        }

        bool hasNext() const override {
            return _first->size() > Ordinal(positionInFirst) || _second->size() > Ordinal(positionInSecond);
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<PrependGenerator>(_first, _second);
        }
    };

    class InsertAtGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _first;
        std::shared_ptr<LazySequenceMiImpl<T>> _second;
        size_t insertPosition;
        size_t positionInFirst;
        size_t positionInSecond;

    public:
        InsertAtGenerator(const std::shared_ptr<LazySequenceMiImpl<T>> &first,
                          const std::shared_ptr<LazySequenceMiImpl<T>> &second,
                          size_t position
        ) {
            _first = first;
            _second = second;
            insertPosition = position;
            positionInFirst = 0;
            positionInSecond = 0;
        }

        T getNext() override {
            if (insertPosition == positionInFirst) {
                Optional<T> secondValue = _second->getOptional(positionInSecond++);
                if (secondValue.hasValue()) {
                    return secondValue.getValue();
                }
            }
            return _first->get(positionInFirst++);
        }

        bool hasNext() const override {
            if (insertPosition == positionInFirst) {
                return _second->size() > Ordinal(positionInSecond) || _first->size() > Ordinal(positionInFirst);
            }
            return _first->size() > Ordinal(positionInFirst);
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<InsertAtGenerator>(_first, _second, insertPosition);
        }
    };

    class ReplaceGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _sequence;

        LazySequenceMiImpl<T> _pattern;
        std::shared_ptr<LazySequenceMiImpl<T>> _replace;

        size_t sequencePosition = 0;
        size_t replacePosition = 0;


        bool isShouldReplace() {
            Optional<T> optionalValue = _sequence->getOptional(sequencePosition);
            if (!optionalValue.hasValue()) return false;
            T value = optionalValue.getValue();

            size_t sequenceComparePosition = sequencePosition;
            size_t patternComparePosition = 0;
            while (value == _pattern[patternComparePosition]) {
                patternComparePosition++;
                sequenceComparePosition++;

                if (patternComparePosition == _pattern.getMaterializedCount()) {
                    sequencePosition += patternComparePosition;
                    return true;
                }

                optionalValue = _sequence->getOptional(sequenceComparePosition);
                if (!optionalValue.hasValue()) return false;
                value = optionalValue.getValue();
            }

            return false;
        }

    public:
        ReplaceGenerator(const std::shared_ptr<LazySequenceMiImpl<T>> &sequence, const LazySequenceMiImpl<T> &pattern,
                         const std::shared_ptr<LazySequenceMiImpl<T>> &replacement) {

            if (pattern.isInfinite) throw Exception("Cannot replace infinite subsequence");

            _sequence = sequence;
            _pattern = pattern;
            _replace = replacement;
        }

        T getNext() override {
            if (replacePosition == 0) {
                if (isShouldReplace()) {
                    return _replace->get(replacePosition++);
                }
                return _sequence->get(sequencePosition++);
            }

            Optional<T> replaceValue = _replace->getOptional(replacePosition++);
            if (!replaceValue.hasValue()) {
                replacePosition = 0;

                if (isShouldReplace()) {
                    return _replace->get(replacePosition++);
                }
                return _sequence->get(sequencePosition++);
            }

            return replaceValue.getValue();

        }

        bool hasNext() const override {
            return _sequence->size() > Ordinal(sequencePosition);
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<ReplaceGenerator>(_sequence, _pattern, _replace);
        }
    };

    class SkipGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _sequence;
        size_t startSkip;
        size_t endSkip;
        size_t sequencePosition;

    public:
        SkipGenerator(std::shared_ptr<LazySequenceMiImpl<T>> sequence, size_t start, size_t end) {
            _sequence = sequence;
            startSkip = start;
            endSkip = end;
            sequencePosition = 0;
        }

        T getNext() override {
            if (sequencePosition == startSkip) {
                sequencePosition = endSkip + 1;
            }
            return _sequence->get(sequencePosition++);
        }

        bool hasNext() const override {
            if (sequencePosition == startSkip) {
                return _sequence->size() > endSkip + 1;
            }
            return _sequence->size() > sequencePosition;
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<SkipGenerator>(_sequence, startSkip, endSkip);
        }
    };

    class WhereGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _sequence;
        std::function<bool(T)> _predicate;

        size_t sequencePosition;

    public:

        WhereGenerator(std::shared_ptr<LazySequenceMiImpl<T>> sequence, std::function<bool(T)> predicate) {
            _sequence = sequence;
            _predicate = predicate;
            sequencePosition = 0;
        }

        T getNext() override {
            T value = _sequence->get(sequencePosition++);
            while (!_predicate(value)) {
                value = _sequence->get(sequencePosition++);
            }
            return value;
        }

        bool hasNext() const override {
            return _sequence->size() > Ordinal(sequencePosition);
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<WhereGenerator>(_sequence, _predicate);
        }

    };

    template <class R>
    class MapGenerator : public Generator {
    private:
        std::shared_ptr<LazySequenceMiImpl<T>> _sequence;
        std::function<R(T)> _transform;

        size_t sequencePosition;

    public:

        MapGenerator(std::shared_ptr<LazySequenceMiImpl<T>> sequence, std::function<R(T)> transform) {
            _sequence = sequence;
            _transform = transform;
            sequencePosition = 0;
        }

        T getNext() override {
            T value = _sequence->get(sequencePosition++);
            return _transform(value);
        }

        bool hasNext() const override {
            return _sequence->size() > Ordinal(sequencePosition);
        }

        std::unique_ptr<Generator> clone(LazySequenceMiImpl<T>*) const override {
            return std::make_unique<MapGenerator>(_sequence, _transform);
        }

    };

private:
    std::unique_ptr<Generator> generator;

public:
    LazySequenceMiImpl() {
        materialized = ListSequence<T>();
        generator = nullptr;
        isInfinite = false;
    }


    LazySequenceMiImpl(const ListSequence<T> &items) {
        materialized = ListSequence<T>(items);
        generator = nullptr;
        isInfinite = false;
    }

    LazySequenceMiImpl(std::initializer_list<T> items) {
        materialized = ListSequence<T>(items);
        generator = nullptr;
        isInfinite = false;
    }

    LazySequenceMiImpl(std::function<T(ListSequence<T> &)> generatorFunc,
                       size_t arity,
                       ListSequence<T> items = ListSequence<T>()
    ) {
        materialized = ListSequence<T>(items);
        isInfinite = true;
        generator = std::make_unique<FunctionGenerator>(this, arity, generatorFunc);
    }

    LazySequenceMiImpl(const LazySequenceMiImpl &other) {
        materialized = ListSequence<T>(other.materialized);
        isInfinite = other.isInfinite;
        if (other.generator) {
            generator = other.generator->clone(this);
        } else {
            generator = nullptr;
        }
    }

    LazySequenceMiImpl &operator=(const LazySequenceMiImpl &other) {
        if (this != &other) {
            materialized = ListSequence<T>(other.materialized);
            isInfinite = other.isInfinite;

            if (other.generator) {
                generator = other.generator->clone(this);
            } else {
                generator = nullptr;
            }
        }
        return *this;
    }

    T get(size_t index) {
        if (index < materialized.size()) {
            return materialized.get(index);
        }
        if (generator == nullptr) {
            throw IndexOutOfRangeException();
        }

        while (materialized.size() <= index) {
            if (!generator->hasNext()) {
                throw IndexOutOfRangeException();
            }
            T nextItem = generator->getNext();
            materialized.append(nextItem);
        }

        return materialized.get(index);
    }

    Optional<T> getOptional(size_t index) {
        try {
            T value = get(index);
            return Optional(value);
        } catch (Exception &e) {
            return Optional<T>();
        }
    }

    T getFirst() {
        if (materialized.size() == 0 && generator != nullptr) {
            return get(0);
        }
        if (materialized.size() == 0) {
            throw IndexOutOfRangeException();
        }
        return materialized.get(0);
    }

    T getLast() {
        if (isInfinite) {
            throw Exception("Cannot get last element of infinite sequence");
        }
        if (materialized.size() == 0) {
            throw IndexOutOfRangeException();
        }
        return materialized.get(materialized.size() - 1);
    }

private:
    std::shared_ptr<LazySequenceMiImpl<T>> createFromGenerator(const Generator &newGenerator, bool infinite) const {
        LazySequenceMiImpl<T> result;
        result.generator = newGenerator.clone(&result);
        result.materialized = ListSequence<T>();
        result.isInfinite = infinite;

        return std::make_shared<LazySequenceMiImpl>(result);
    }

public:
    std::shared_ptr<LazySequenceMiImpl<T>> skip(size_t start, size_t end) {
        return createFromGenerator(
                SkipGenerator(std::make_shared<LazySequenceMiImpl<T>>(*this), start, end),
                isInfinite
        );
    }

    std::shared_ptr<LazySequenceMiImpl<T>> append(const LazySequenceMiImpl<T> &other) const {
        return createFromGenerator(
                AppendGenerator(std::make_shared<LazySequenceMiImpl<T>>(*this),
                                std::make_shared<LazySequenceMiImpl<T>>(other)),
                isInfinite || other.isInfinite
        );
    }

    std::shared_ptr<LazySequenceMiImpl<T>> append(const T &item) {
        return append(LazySequenceMiImpl<T>({item}));
    }

    std::shared_ptr<LazySequenceMiImpl<T>> prepend(const LazySequenceMiImpl<T> &other) {
        return createFromGenerator(
                PrependGenerator(std::make_shared<LazySequenceMiImpl<T>>(*this),
                                 std::make_shared<LazySequenceMiImpl<T>>(other)),
                isInfinite || other.isInfinite
        );
    }

    std::shared_ptr<LazySequenceMiImpl<T>> prepend(const T &item) {
        return prepend(LazySequenceMiImpl<T>({item}));
    }

    std::shared_ptr<LazySequenceMiImpl<T>> insertAt(size_t index, const LazySequenceMiImpl<T> &sequence) {
        return createFromGenerator(
                InsertAtGenerator(std::make_shared<LazySequenceMiImpl<T>>(*this),
                                  std::make_shared<LazySequenceMiImpl<T>>(sequence), index),
                isInfinite || sequence.isInfinite
        );
    }

    std::shared_ptr<LazySequenceMiImpl<T>> insertAt(size_t index, const T &item) {
        return insertAt(index, LazySequenceMiImpl<T>({item}));
    }

    std::shared_ptr<LazySequenceMiImpl<T>>
    replace(const LazySequenceMiImpl<T> &pattern, const LazySequenceMiImpl<T> &replacement) {
        return createFromGenerator(
                ReplaceGenerator(std::make_shared<LazySequenceMiImpl<T>>(*this),
                                 pattern,
                                 std::make_shared<LazySequenceMiImpl<T>>(replacement)),
                isInfinite || replacement.isInfinite
        );
    }

    std::shared_ptr<LazySequenceMiImpl<T>> replace(const T &item, const T &replacement) {
        return prepend(LazySequenceMiImpl<T>({item}), LazySequenceMiImpl<T>({replacement}));
    }

    std::shared_ptr<LazySequenceMiImpl<T>> getSubsequence(size_t start, size_t end) {
        if (end < start) {
            throw Exception("End index must be >= start index");
        }

        ListSequence<T> subItems;
        for (size_t i = start; i <= end; i++) {
            subItems.append(this->get(i));
        }

        return std::make_shared<LazySequenceMiImpl<T>>(subItems);
    }

    template<typename R>
    std::shared_ptr<LazySequenceMiImpl<R>> map(std::function<R(T)> transform) {
        LazySequenceMiImpl<R> result;
        result.generator = std::make_unique<MapGenerator<R>>(std::make_shared<LazySequenceMiImpl<T>>(*this), transform);
        result.materialized = ListSequence<R>();
        result.isInfinite = isInfinite;

        return std::make_shared<LazySequenceMiImpl<R>>(result);
    }

    std::shared_ptr<LazySequenceMiImpl<T>> where(std::function<bool(T)> predicate) {
        return createFromGenerator(WhereGenerator(std::make_shared<LazySequenceMiImpl<T>>(*this), predicate), isInfinite);

    }

    size_t getMaterializedCount() const {
        return materialized.size();
    }

    bool isEmpty() const {
        return materialized.size() == 0 && (generator == nullptr || !generator->hasNext());
    }

    Ordinal size() const {
        if (generator && generator->hasNext()) {
            return Ordinal();
        } else {
            return Ordinal(getMaterializedCount());
        }
    }

    bool getIsInfinite() const {
        return isInfinite;
    }

    T operator[](size_t index) {
        return get(index);
    }
};

#endif // LAZYSEQUENCE_H