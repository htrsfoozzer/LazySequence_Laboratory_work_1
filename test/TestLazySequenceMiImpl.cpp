#include "util/testUtil.h"
#include "../lazy/LazySequenceMiImpl.h"

template<class T>
ListSequence<T> getMaterialized(LazySequenceMiImpl<T> &seq) {
    auto listSequence = ListSequence<T>();
    for (int i = 0; i < seq.getMaterializedCount(); i++) {
        listSequence += seq.get(i);
    }
    return listSequence;
}


void testLazySequenceMiImplConstructors() {
    LazySequenceMiImpl<int> seq1;
    assertEqual(true, seq1.isEmpty(), "Test 1 LazySequenceMiImpl default constructor - empty");
    assertEqual(false, seq1.getIsInfinite(), "Test 1 LazySequenceMiImpl default constructor - not infinite");

    LazySequenceMiImpl<int> seq2({1, 2, 3, 4, 5});
    assertEqual(ListSequence<int>({1, 2, 3, 4, 5}), getMaterialized<int>(seq2),
                "Test 2 LazySequenceMiImpl initializer list constructor");
    assertEqual(5, (int) seq2.getMaterializedCount(), "Test 2 LazySequenceMiImpl materialized count");

    ListSequence<int> list({10, 20, 30});
    LazySequenceMiImpl<int> seq3(list);
    assertEqual(ListSequence<int>({10, 20, 30}), getMaterialized<int>(seq3),
                "Test 3 LazySequenceMiImpl ListSequence constructor");

    auto fibonacciFunc = [](ListSequence<int> &seq) -> int {
        if (seq.size() == 0) return 0;
        if (seq.size() == 1) return 1;
        return seq.get(seq.size() - 1) + seq.get(seq.size() - 2);
    };

    ListSequence<int> fibInitial({0, 1});
    LazySequenceMiImpl<int> seq4(fibonacciFunc, 2, fibInitial);
    assertEqual(true, seq4.getIsInfinite(), "Test 4 LazySequenceMiImpl generator constructor - infinite");
    assertEqual(2, (int) seq4.getMaterializedCount(), "Test 4 LazySequenceMiImpl initial materialized count");

    assertEqual(1, seq4.get(2), "Test 4 LazySequenceMiImpl fib[2]");
    assertEqual(2, seq4.get(3), "Test 4 LazySequenceMiImpl fib[3]");
    assertEqual(3, seq4.get(4), "Test 4 LazySequenceMiImpl fib[4]");
}

void testLazySequenceMiImplGetOperations() {
    LazySequenceMiImpl<int> seq({10, 20, 30, 105, 41});

    assertEqual(10, seq.get(0), "Test 5 LazySequenceMiImpl get first element");
    assertEqual(30, seq.get(2), "Test 5 LazySequenceMiImpl get middle element");
    assertEqual(41, seq.get(4), "Test 5 LazySequenceMiImpl get last element");

    assertEqual(10, seq.getFirst(), "Test 6 LazySequenceMiImpl getFirst");
    assertEqual(41, seq.getLast(), "Test 6 LazySequenceMiImpl getLast");

    auto optional1 = seq.getOptional(2);
    assertEqual(true, optional1.hasValue(), "Test 7 LazySequenceMiImpl getOptional valid index");
    assertEqual(30, optional1.getValue(), "Test 7 LazySequenceMiImpl getOptional value");

    auto optional2 = seq.getOptional(10);
    assertEqual(false, optional2.hasValue(), "Test 7 LazySequenceMiImpl getOptional out of range");

    assertEqual(20, seq[1], "Test 8 LazySequenceMiImpl operator[]");
    assertEqual(105, seq[3], "Test 8 LazySequenceMiImpl operator[]");
}

void testLazySequenceMiImplAppendPrepend() {
    LazySequenceMiImpl<int> seq1({1, 2, 3});
    auto sequence = LazySequenceMiImpl<int>(
            [](ListSequence<int> &seq) -> int {
                return seq[0] + seq[1];
            },
            2,
            ListSequence<int>({4, 4})
    );
    auto seq1Appended = seq1.append(sequence);

    assertEqual(20, (int) seq1Appended->get(7), "Test 10 LazySequenceMiImpl append");

    auto seq1Prepended = seq1.prepend(0);
    assertEqual(0, seq1Prepended->get(0), "Test 11 LazySequenceMiImpl prepend item");

    LazySequenceMiImpl<int> seq3({-2, -1});
    auto seq1PrependedSeq = seq1.prepend(seq3);

    ListSequence<int> expectedPrepend({-2, -1, 1, 2, 3});
    for (size_t i = 0; i < 5; i++) {
        seq1PrependedSeq->get(i);
    }
    assertEqual(expectedPrepend, getMaterialized(*seq1PrependedSeq),
                "Test 12 LazySequenceMiImpl prepend sequence");
}

void testLazySequenceMiImplInsertAt() {
    LazySequenceMiImpl<int> seq({1, 2, 3, 4});
    auto seqInserted = seq.insertAt(2, 99);

    ListSequence<int> expectedInsert({1, 2, 99, 3, 4});
    for (size_t i = 0; i < 5; i++) {
        seqInserted->get(i);
    }
    assertEqual(expectedInsert, getMaterialized(*seqInserted),
                "Test 13 LazySequenceMiImpl insertAt item");

    LazySequenceMiImpl<int> insertSeq({10, 20});
    auto seqInsertedSeq = seq.insertAt(1, insertSeq);

    ListSequence<int> expectedInsertSeq({1, 10, 20, 2, 3, 4});
    for (size_t i = 0; i < 6; i++) {
        seqInsertedSeq->get(i);
    }
    assertEqual(expectedInsertSeq, getMaterialized(*seqInsertedSeq),
                "Test 14 LazySequenceMiImpl insertAt sequence");
}

void testLazySequenceMiImplSkip() {
    LazySequenceMiImpl<int> seq({0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
    auto skippedSeq = seq.skip(2, 5);

    ListSequence<int> expectedSkip({0, 1, 6, 7, 8, 9});
    for (size_t i = 0; i < 6; i++) {
        skippedSeq->get(i);
    }
    assertEqual(expectedSkip, getMaterialized(*skippedSeq),
                "Test 15 LazySequenceMiImpl skip");
}

void testLazySequenceMiImplGetSubsequence() {
    LazySequenceMiImpl<int> seq({0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
    auto subSeq = seq.getSubsequence(2, 6);

    ListSequence<int> expectedSub({2, 3, 4, 5, 6});
    assertEqual(expectedSub, getMaterialized(*subSeq),
                "Test 16 LazySequenceMiImpl getSubsequence");
}

void testLazySequenceMiImplMap() {
    LazySequenceMiImpl<int> seq({1, 2, 3, 4, 5});

    auto square = [](int x) { return x * x; };
    auto mappedSeq = seq.map<int>(square);

    mappedSeq->get(4);
    ListSequence<int> expectedMap({1, 4, 9, 16, 25});
    assertEqual(expectedMap, getMaterialized(*mappedSeq),
                "Test 17 LazySequenceMiImpl map");
}

void testLazySequenceMiImplWhere() {
    LazySequenceMiImpl<int> seq({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    auto isEven = [](int x) { return x % 2 == 0; };
    auto filteredSeq = seq.where(isEven);

    ListSequence<int> expectedFilter({2, 4, 6, 8, 10});
    for (size_t i = 0; i < 5; i++) {
        filteredSeq->get(i);
    }
    assertEqual(expectedFilter, getMaterialized(*filteredSeq),
                "Test 18 LazySequenceMiImpl where");
}

void testLazySequenceMiImplReplace() {
    LazySequenceMiImpl<int> seq({1, 2, 3, 2, 4, 2, 5});
    LazySequenceMiImpl<int> pattern({3});
    LazySequenceMiImpl<int> replacement = LazySequenceMiImpl<int>(
            [](ListSequence<int> &seq) -> int {
                return seq[0] * seq[1];
            },
            2,
            ListSequence<int>({5, 2})
    );

    auto replacedSeq = seq.replace(pattern, replacement);
    assertEqual(200, replacedSeq->get(6),
                "Test 19 LazySequenceMiImpl replace at index = 6");
}

void testLazySequenceMiImplSizeAndInfinite() {
    LazySequenceMiImpl<int> finiteSeq({1, 2, 3, 4, 5});

    assertEqual(false, finiteSeq.getIsInfinite(), "Test 20 LazySequenceMiImpl finite sequence not infinite");
    assertEqual(false, finiteSeq.size().isInfinite(), "Test 20 LazySequenceMiImpl finite Ordinal");
    assertEqual(5, (int) finiteSeq.size().getFiniteValue(), "Test 20 LazySequenceMiImpl finite size");

    auto infiniteFunc = [](ListSequence<int> &seq) -> int {
        return seq.size() + 1;
    };

    LazySequenceMiImpl<int> infiniteSeq(infiniteFunc, 0);
    assertEqual(true, infiniteSeq.getIsInfinite(), "Test 21 LazySequenceMiImpl infinite sequence");
    assertEqual(true, infiniteSeq.size().isInfinite(), "Test 21 LazySequenceMiImpl infinite Ordinal");

    LazySequenceMiImpl<int> emptySeq;
    assertEqual(true, emptySeq.isEmpty(), "Test 22 LazySequenceMiImpl empty sequence");
}

void testLazySequenceMiImplCopyOperations() {
    LazySequenceMiImpl<int> original({1, 2, 3});

    LazySequenceMiImpl<int> copy(original);

    assertEqual(getMaterialized(original), getMaterialized(copy),
                "Test 23 LazySequenceMiImpl copy constructor");

    LazySequenceMiImpl<int> assigned;
    assigned = original;

    assertEqual(getMaterialized(original), getMaterialized(assigned),
                "Test 24 LazySequenceMiImpl assignment operator");
}

void testLazySequenceMiImplInfiniteGeneration() {
    auto fibonacciFunc = [](ListSequence<int> &seq) -> int {
        if (seq.size() == 0) return 0;
        if (seq.size() == 1) return 1;
        return seq.get(seq.size() - 1) + seq.get(seq.size() - 2);
    };

    ListSequence<int> fibInitial({0, 1});
    LazySequenceMiImpl<int> fibSeq(fibonacciFunc, 2, fibInitial);

    assertEqual(0, fibSeq.get(0), "Test 25 LazySequenceMiImpl fib[0]");
    assertEqual(1, fibSeq.get(1), "Test 25 LazySequenceMiImpl fib[1]");
    assertEqual(1, fibSeq.get(2), "Test 25 LazySequenceMiImpl fib[2]");
    assertEqual(2, fibSeq.get(3), "Test 25 LazySequenceMiImpl fib[3]");
    assertEqual(3, fibSeq.get(4), "Test 25 LazySequenceMiImpl fib[4]");
    assertEqual(5, fibSeq.get(5), "Test 25 LazySequenceMiImpl fib[5]");
    assertEqual(8, fibSeq.get(6), "Test 25 LazySequenceMiImpl fib[6]");
    assertEqual(13, fibSeq.get(7), "Test 25 LazySequenceMiImpl fib[7]");

    assertEqual(55, fibSeq.get(10), "Test 25 LazySequenceMiImpl fib[10]");
    assertEqual(6765, fibSeq.get(20), "Test 25 LazySequenceMiImpl fib[20]");
}

void testLazySequenceMiImplComplexOperations() {
    LazySequenceMiImpl<int> seq({1, 2, 3});

    auto complexSeq = seq.prepend(0)
            ->append(4)
            ->insertAt(3, 99)
            ->map<int>([](int x) { return x * 2; })
            ->where([](int x) { return x > 5; });

    complexSeq->get(2);

    assertEqual(ListSequence<int>({198, 6, 8}), getMaterialized(*complexSeq), "Test 26 LazySequenceMiImpl operation combination");
}


void testLazySequenceMiImpl() {
    testLazySequenceMiImplConstructors();
    testLazySequenceMiImplGetOperations();
    testLazySequenceMiImplAppendPrepend();
    testLazySequenceMiImplInsertAt();
    testLazySequenceMiImplSkip();
    testLazySequenceMiImplGetSubsequence();
    testLazySequenceMiImplMap();
    testLazySequenceMiImplWhere();
    testLazySequenceMiImplReplace();
    testLazySequenceMiImplSizeAndInfinite();
    testLazySequenceMiImplCopyOperations();
    testLazySequenceMiImplInfiniteGeneration();
    testLazySequenceMiImplComplexOperations();
}
