#include "util/testUtil.h"
#include "../lazy/LazySequencePiImpl.h"

template<class T>
ListSequence<T> getMaterialized(LazySequencePiImpl<T> &seq, int prepends = 0) {
    auto listSequence = ListSequence<T>();
    for (int i = 0; i < seq.getMaterializedCount(); i++) {
        listSequence += seq.get(i - prepends);
    }
    return listSequence;
}

void testLazySequenceConstructors() {
    LazySequencePiImpl<int> seq1;
    assertEqual(ListSequence<int>(), getMaterialized<int>(seq1), "Test 1 LazySequencePiImpl default constructor");

    LazySequencePiImpl<int> seq2({1, 2, 3, 4, 5});
    assertEqual(ListSequence<int>({1, 2, 3, 4, 5}), getMaterialized<int>(seq2),
                "Test 2 LazySequencePiImpl initializer list constructor");

    int arr[] = {10, 20, 30};
    LazySequencePiImpl<int> seq3(arr, 3);
    assertEqual(ListSequence<int>({10, 20, 30}), getMaterialized<int>(seq3), "Test 3 LazySequencePiImpl array constructor");
}

void testLazySequenceGetOperations() {
    auto initial = ListSequence<int>({10, 20, 30, 105, 41});
    LazySequencePiImpl<int> sequence(
            [](Sequence<int> *seq) {
                return seq->getLast() + seq->get(seq->size() - 2);
            },
            &initial
    );

    assertEqual(105, sequence.get(3), "Test 4 LazySequencePiImpl get element from initial");
    assertEqual(146, sequence.get(5), "Test 5 LazySequencePiImpl get first generated element");
    assertEqual(10, sequence.getFirst(), "Test 6 LazySequencePiImpl get first element");
}

void testLazySequenceModificationOperations() {
    LazySequencePiImpl<int> seq({1, 2, 3});

    seq.append(100);
    assertEqual(ListSequence<int>({1, 2, 3, 100}), getMaterialized(seq), "Test 7 LazySequencePiImpl append");

    seq.prepend(52);
    seq.prepend(43);
    seq.prepend(77);
    assertEqual(43, seq.get(-2), "Test 8 LazySequencePiImpl prepend content at -2 index");

    seq.insertAt(99, 2);
    assertEqual(ListSequence<int>({77, 43, 52, 1, 2, 99, 3, 100}), getMaterialized(seq, 3),
                "Test 9 LazySequencePiImpl insertAt");
}

void testLazySequenceRemoveOperations() {
    LazySequencePiImpl<int> seq({1, 2, 3, 4, 5});

    seq.removeAt(2);
    assertEqual(4, (int) seq.getMaterializedCount(), "Test 10 LazySequencePiImpl removeAt size");

    seq.removeFirst();
    assertEqual(3, (int) seq.getMaterializedCount(), "Test 11 LazySequencePiImpl removeFirst size");
}

void testLazySequenceSubsequence() {
    auto initial = new ListSequence<int>({0, 1, 2, 3, 56, 41});
    LazySequencePiImpl<int> seq(
            [](Sequence<int> *s) {
                return s->getLast() * s->get(s->size() - 2);
            },
            initial
    );
    seq.prepend(52);
    seq.prepend(43);
    seq.prepend(77);

    LazySequencePiImpl<int> *subSeq = seq.getSubsequence(-1, 3);
    assertEqual(ListSequence<int>({52, 0, 1, 2, 3, 56}), getMaterialized(*subSeq),
                "Test 12 LazySequencePiImpl getSubsequence");

    delete subSeq;
}

void testLazySequenceMap() {
    LazySequencePiImpl<int> seq({1, 2, 3, 4, 5});

    auto square = [](int x) { return x * x; };
    auto mappedSeq = seq.map<int>(square);

    assertEqual(ListSequence<int>({1, 4, 9, 16, 25}), getMaterialized(mappedSeq), "Test 13 LazySequencePiImpl map");
}

void testLazySequenceFilter() {
    LazySequencePiImpl<int> seq({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    auto isEven = [](int x) { return x % 2 == 0; };
    auto filteredSeq = seq.filter(isEven);

    assertEqual(ListSequence<int>({2, 4, 6, 8, 10}), getMaterialized(filteredSeq), "Test 14 LazySequencePiImpl filter");
}

void testLazySequenceReduce() {
    LazySequencePiImpl<int> seq({1, 2, 3, 4, 5});

    auto product = [](int acc, int x) { return acc * x; };
    int productResult = seq.reduce<int>(1, product);

    assertEqual(120, productResult, "Test 15 LazySequencePiImpl reduce");
}

void testLazySequenceConcat() {
    LazySequencePiImpl<int> seq1({1, 2, 3});
    LazySequencePiImpl<int> seq2({4, 5, 6});
    seq1.prepend(-100);
    seq2.append(43);
    seq2.prepend(555);

    auto concatenated = seq1.concat(seq2);

    assertEqual(ListSequence<int>({555, -100, 1, 2, 3, 4, 5, 6, 43}), getMaterialized(concatenated),
                "Test 16 LazySequencePiImpl concat");
}

void testLazySequenceInfiniteGeneration() {
    auto fibonacciRule = [](Sequence<int> *seq) -> int {
        if (seq->size() == 0) return 0;
        if (seq->size() == 1) return 1;
        return seq->get(seq->size() - 1) + seq->get(seq->size() - 2);
    };

    ListSequence<int> initial({0, 1});
    LazySequencePiImpl<int> fibSeq(fibonacciRule, &initial);

    assertEqual(6765, fibSeq.get(20), "Test 17 LazySequencePiImpl::infinite generation fib[20]");
}

void testLazySequenceCardinal() {
    LazySequencePiImpl<int> finiteSeq({1, 2, 3});
    ListSequence<int> initial({1, 1});
    LazySequencePiImpl<int> infiniteSeq(
            [](Sequence<int> *seq) -> int {
                return seq->getLast()+seq->getFirst();
            },
            &initial
            );

    assertTrue(finiteSeq.getLength().isFinite(), "Test 18 LazySequencePiImpl cardinal finite sequence");
    assertEqual(std::string("3"), finiteSeq.getLength().toString(), "Test 19 LazySequencePiImpl::Ordinal finite value");

    assertTrue(infiniteSeq.getLength().isInfinite(), "Test 20 LazySequencePiImpl Ordinal infinite sequence");
    assertEqual(std::string("∞"), infiniteSeq.getLength().toString(), "Test 21 LazySequencePiImpl Ordinal infinite sequence");
}

void testLazySequence() {
    testLazySequenceConstructors();
    testLazySequenceGetOperations();
    testLazySequenceModificationOperations();
    testLazySequenceRemoveOperations();
    testLazySequenceSubsequence();
    testLazySequenceMap();
    testLazySequenceFilter();
    testLazySequenceReduce();
    testLazySequenceConcat();
    testLazySequenceInfiniteGeneration();
    testLazySequenceCardinal();
}

#ifndef LABA4_LAZYSEQUENCETESTS_H
#define LABA4_LAZYSEQUENCETESTS_H

void testLazySequence();

#endif //LABA4_LAZYSEQUENCETESTS_H