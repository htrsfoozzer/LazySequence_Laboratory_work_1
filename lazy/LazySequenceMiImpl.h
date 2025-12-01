#ifndef LAZYSEQUENCE_H
#define LAZYSEQUENCE_H

#include "../collection/sequence/ListSequence.h"
#include <functional>
#include <optional>
#include "Ordinal.h"

template<typename T>
class LazySequenceMiImpl {
private:
    ListSequence<T> *materialized;
    bool isInfinite;

    class Generator {
    public:
        virtual ~Generator() = default;

        virtual T getNext() = 0;

        virtual bool hasNext() const = 0;

        virtual Generator *clone() const = 0;
    };

    class FunctionGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_owner;
        size_t generatorArity;
        std::function<T(ListSequence<T> &)> generator;

    public:
        FunctionGenerator(LazySequenceMiImpl<T> *owner, size_t arity,
                          std::function<T(ListSequence<T> &)> gen) {
            _owner = owner;
            generatorArity = arity;
            generator = gen;
        }

        T getNext() override {
            int size = _owner->getMaterializedCount();
            if (generatorArity > size) throw IndexOutOfRangeException();

            ListSequence<T> items;
            if (size > 0) {
                items = _owner->materialized->getSubSequence(size - generatorArity - 1, size - 1);
            }

            T result = generator(items);
            return result;
        }

        bool hasNext() const override {
            return true;
        }

        Generator *clone() const override {
            return new FunctionGenerator(*this);
        }
    };

    class AppendGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_owner;
        LazySequenceMiImpl<T> _other;
        Generator* originalGenerator;
        size_t currentPosition;

    public:
        AppendGenerator(LazySequenceMiImpl<T> *owner, const LazySequenceMiImpl<T> &other) {
            originalGenerator = owner->generator;
            _owner = owner;
            _other = other;
            currentPosition = 0;
        }

        T getNext() override {
            if (originalGenerator != nullptr) {
                if (originalGenerator->hasNext()) {
                    return originalGenerator->getNext();
                }
            }

            return _other.get(currentPosition++);
        }

        bool hasNext() const override {
            if (originalGenerator != nullptr) {
                return originalGenerator->hasNext() || _other.size() > Ordinal(currentPosition);
            } else {
                return _other.size() > Ordinal(currentPosition);
            }
        }

        Generator *clone() const override {
            return new AppendGenerator(*this);
        }
    };

    class PrependGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_owner;
        LazySequenceMiImpl<T> _other;
        ListSequence<T> *ownerMaterialized;
        Generator* originalGenerator;
        size_t currentPosition;

    public:
        PrependGenerator(LazySequenceMiImpl<T> *owner, const LazySequenceMiImpl<T> &other) {
            _owner = owner;
            _other = other;
            ownerMaterialized = owner->materialized;
            owner->materialized = _other.materialized;
            originalGenerator = owner->generator->clone();
            currentPosition = 0;
        }

        T getNext() override {
            if (_other.isInfinite) {
                return _other->generator->getNext();
            }

            if (currentPosition < ownerMaterialized->size()) {
                return ownerMaterialized->get(currentPosition++);
            } else {
                return originalGenerator->getNext();
            }
        }

        bool hasNext() const override {
            return originalGenerator->hasNext() || ownerMaterialized->size() > currentPosition;
        }

        Generator *clone() const override {
            return new PrependGenerator(*this);
        }

        ~PrependGenerator() {
            delete ownerMaterialized;
        }
    };

    class InsertAtGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_owner;
        LazySequenceMiImpl<T> _other;
        Generator* originalGenerator;
        size_t insertPosition;
        size_t currentPosition;

        void insertMaterialized() {
            if (insertPosition < _owner->materialized->size()) {
                auto afterPosition = _owner->materialized->getSubSequence(insertPosition, _owner->materialized->size() - 1);
                _owner->materialized = _owner->materialized->getSubSequence(0, insertPosition - 1);

                for (int i = 0; i< _other.materialized->size();i++) {
                    _owner->materialized->append(_other.materialized[i]);
                }

                if (!_other.isInfinite) {
                    for (int i = 0; i< afterPosition->size();i++) {
                        _owner->materialized->append(afterPosition->get(i));
                    }
                } else {
                    currentPosition = _other.materialized->size();
                }
            }
        }

    public:
        InsertAtGenerator(LazySequenceMiImpl<T> *owner, const LazySequenceMiImpl<T> &other, size_t position) {
            _owner = owner;
            _other = other;
            originalGenerator = owner->generator;
            insertPosition = position;
            currentPosition = 0;
            insertMaterialized();
        }

        T getNext() override {
            if (insertPosition > _owner->materialized->size()) {
                return originalGenerator->getNext();
            }
            if (currentPosition < _other->getMaterializedCount() || _other.isInfinite) {
                return _other.get(currentPosition++);
            }
            return originalGenerator->getNext();
        }

        bool hasNext() const override {
            if (originalGenerator != nullptr) {
                return originalGenerator->hasNext() || _other.size() > Ordinal(currentPosition);
            } else {
                return _other.size() > Ordinal(currentPosition);
            }
        }

        Generator *clone() const override {
            return new InsertAtGenerator(*this);
        }
    };

    class ReplaceGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_owner;
        LazySequenceMiImpl<T> pattern;
        LazySequenceMiImpl<T> replace;
        Generator *originalGenerator;

        int replaceIndex = -1;

        bool replaceMaterialized() {
            auto _materialized = _owner->materialized;
            int j = 0;
            int startIndex = -1;

            for (int i = 0; i < _materialized->size(); i++) {
                if (_materialized->get(i) == pattern[j]) {
                    j++;
                } else {
                    j = 0;
                }
                if (j == pattern.getMaterializedCount()) {
                    startIndex = i - j;
                    break;
                }
            }

            if (startIndex == -1) return false;

            for (int i = 0; i < pattern.getMaterializedCount(); i++) {
                _materialized->remove(startIndex);
            }

            for (int i = 0; i < replace.getMaterializedCount(); i++) {
                _materialized->insertAt(startIndex + i, replace[i]);
            }
            return true;
        }

    public:
        ReplaceGenerator(LazySequenceMiImpl<T> *owner, const LazySequenceMiImpl<T> &subsequence,
                         const LazySequenceMiImpl<T> &replacement) {
            _owner = owner;
            pattern = subsequence;
            replace = replacement;
            originalGenerator = owner->generator;

            if (subsequence.isInfinite) throw Exception("Cannot replace infinite subsequence");
            while (replaceMaterialized()) {}
        }

        T getNext() override {
            if (replaceIndex != -1) {
                if (replaceIndex >= replace.getMaterializedCount()) {
                    replaceIndex = -1;
                } else {
                    T item = replace[replaceIndex];
                    replaceIndex++;
                    return item;
                }
            }
            T newItem = originalGenerator->getNext();
            _owner->materialized->append(newItem);
            int i = 0;
            while (pattern[i] == newItem) {
                i++;
                if (i == pattern.getMaterializedCount()) {
                    break;
                }
                newItem = originalGenerator->getNext();
                _owner->materialized->append(newItem);
            }
            for (int j = 0; j < i; j++) {
                size_t lastIndex = _owner->materialized->size() - 1;
                _owner->materialized->remove(lastIndex);
            }
            if (i == pattern.getMaterializedCount()) {
                replaceIndex = 1;
                return replace[0];
            }
            return originalGenerator->getNext();
        }

        bool hasNext() const override {
            return originalGenerator->hasNext();
        }

        Generator *clone() const override {
            return new ReplaceGenerator(*this);
        }
    };

    class SkipGenerator : public Generator {
    private:
        LazySequenceMiImpl<T> *_parent;
        Generator* originalGenerator;
        size_t startSkip;
        size_t endSkip;
        size_t currentPosition;

    public:
        SkipGenerator(LazySequenceMiImpl<T> *parent, size_t start, size_t end) {
            _parent = parent;
            startSkip = start;
            endSkip = end;
            currentPosition = 0;
        }

        T getNext() override {
            while (currentPosition >= startSkip && currentPosition <= endSkip) {
                _parent->get(currentPosition);
                currentPosition++;
            }

            if (currentPosition >= _parent->materialized->size()) {
                throw IndexOutOfRangeException();
            }

            return _parent->get(currentPosition++);
        }

        bool hasNext() const override {
            return currentPosition < _parent->materialized->size() ||
                   _parent->generator != nullptr;
        }

        Generator *clone() const override {
            return new SkipGenerator(*this);
        }
    };

private:
    Generator *generator;

public:
    LazySequenceMiImpl() {
        materialized = new ListSequence<T>();
        generator = nullptr;
        isInfinite = false;
    }


    LazySequenceMiImpl(const ListSequence<T> &items) {
        materialized = new ListSequence<T>(items);
        generator = nullptr;
        isInfinite = false;
    }

    LazySequenceMiImpl(std::initializer_list<T> items) {
        materialized = new ListSequence<T>(items);
        generator = nullptr;
        isInfinite = false;
    }

    LazySequenceMiImpl(std::function<T(ListSequence<T> &)> generatorFunc, size_t arity,
                       const ListSequence<T> &initial = ListSequence<T>()) {
        materialized = new ListSequence<T>(initial);
        isInfinite = true;
        generator = new FunctionGenerator(this, arity, generatorFunc);
    }

    LazySequenceMiImpl(const LazySequenceMiImpl &other) {
        materialized = new ListSequence<T>(*other.materialized);
        isInfinite = other.isInfinite;
        if (other.generator) {
            generator = other.generator->clone();
        } else {
            generator = nullptr;
        }
    }

    LazySequenceMiImpl &operator=(const LazySequenceMiImpl &other) {
        if (this != &other) {
            delete materialized;
            delete generator;

            materialized = new ListSequence<T>(*other.materialized);
            isInfinite = other.isInfinite;

            if (other.generator) {
                generator = other.generator->clone();
            } else {
                generator = nullptr;
            }
        }
        return *this;
    }

    T get(size_t index) {
        if (index < materialized->size()) {
            return materialized->get(index);
        }
        if (generator == nullptr) {
            throw IndexOutOfRangeException();
        }

        while (materialized->size() <= index) {
            T nextItem = generator->getNext();
            materialized->append(nextItem);
        }

        return materialized->get(index);
    }

    T getFirst() {
        if (materialized->size() == 0 && generator != nullptr) {
            return get(0);
        }
        if (materialized->size() == 0) {
            throw IndexOutOfRangeException();
        }
        return materialized->get(0);
    }

    T getLast() {
        if (isInfinite) {
            throw Exception("Cannot get last element of infinite sequence");
        }
        if (materialized->size() == 0) {
            throw IndexOutOfRangeException();
        }
        return materialized->get(materialized->size() - 1);
    }

    LazySequenceMiImpl<T> skip(size_t start, size_t end) {
        LazySequenceMiImpl<T> result;
        result.generator = new SkipGenerator(this, start, end);
        result.isInfinite = this->isInfinite;
        return result;
    }

    LazySequenceMiImpl<T>* append(const LazySequenceMiImpl<T> &other) {
        generator = new AppendGenerator(this, other);
        return this;
    }

    LazySequenceMiImpl<T>* append(const T &item) {
        return append(LazySequenceMiImpl<T>({item}));
    }

    LazySequenceMiImpl<T>* prepend(const LazySequenceMiImpl<T> &other) {
        generator = new PrependGenerator(this, other);
        return this;
    }

    LazySequenceMiImpl<T>* prepend(const T &item) {
        return prepend(LazySequenceMiImpl<T>({item}));
    }

    LazySequenceMiImpl<T> insertAt(size_t index, const LazySequenceMiImpl<T> &sequence) {
        auto g = new InsertAtGenerator(this, sequence, index);
        generator = g;
        return this;

    }

    LazySequenceMiImpl<T> insertAt(size_t index, const T &item) {
        return insertAt(index, LazySequenceMiImpl<T>({item}));
    }

    LazySequenceMiImpl<T>* replace(const LazySequenceMiImpl<T> &subsequence, const LazySequenceMiImpl<T> &replacement) {
        generator = new ReplaceGenerator(this, subsequence, replacement);
        return this;
    }

    LazySequenceMiImpl<T>* replace(const T &item, const T &replacement) {
        return prepend(LazySequenceMiImpl<T>({item}), LazySequenceMiImpl<T>({replacement}));
    }

    LazySequenceMiImpl<T> getSubsequence(size_t start, size_t end) {
        if (end < start) {
            throw Exception("End index must be >= start index");
        }

        ListSequence<T> subItems;
        for (size_t i = start; i <= end; i++) {
            subItems.append(this->get(i));
        }

        return LazySequenceMiImpl<T>(subItems);
    }

    template<typename T2>
    LazySequenceMiImpl<T2> map(std::function<T2(T)> mapper) {
        ListSequence<T2> newItems;
        for (size_t i = 0; i < materialized->size(); i++) {
            newItems.append(mapper(materialized->get(i)));
        }

        if (generator != nullptr) {
            auto mapGenerator = [mapper, this](ListSequence<T2> &) -> T2 {
                T nextItem = generator->getNext();
                materialized->append(nextItem);
                return mapper(nextItem);
            };

            LazySequenceMiImpl<T2> result(mapGenerator, 1, newItems);
            return result;
        }

        return LazySequenceMiImpl<T2>(newItems);
    }

    LazySequenceMiImpl<T> where(std::function<bool(T)> predicate) {
        ListSequence<T> newItems;
        for (size_t i = 0; i < materialized->size(); i++) {
            T item = materialized->get(i);
            if (predicate(item)) {
                newItems.append(item);
            }
        }

        if (generator != nullptr) {
            auto whereGenerator = [predicate, this](ListSequence<T> &) -> T {
                T nextItem = generator->getNext();
                materialized->append(nextItem);
                while (!predicate(nextItem)) {
                    nextItem = generator->getNext();
                    materialized->append(nextItem);
                }
                return nextItem;
            };

            LazySequenceMiImpl<T> result(whereGenerator, 1, newItems);
            return result;
        }

        return LazySequenceMiImpl<T>(newItems);
    }

    size_t getMaterializedCount() const {
        return materialized->size();
    }

    bool isEmpty() const {
        return materialized->size() == 0 && (generator == nullptr || !generator->hasNext());
    }

    Ordinal size() const {
        if (isInfinite) {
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

    ~LazySequenceMiImpl() {
        delete materialized;
        delete generator;
    }
};

#endif // LAZYSEQUENCE_H