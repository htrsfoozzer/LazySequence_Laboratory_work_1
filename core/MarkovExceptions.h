#ifndef MARKOV_EXCEPTIONS_H
#define MARKOV_EXCEPTIONS_H

#include "../utils/exceptions/Exception.h"

class FinishedException : public Exception {
public:
    FinishedException(): Exception("Execution has been finished") {};
};

class TapeLengthLimitReachedException: public Exception {
public:
    TapeLengthLimitReachedException(): Exception("Tape length limit reached!") {};
};

#endif // MARKOV_EXCEPTIONS_H
