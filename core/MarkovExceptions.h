#ifndef LABA3_1_STOPEXCEPTION_H
#define LABA3_1_STOPEXCEPTION_H

#include "../utils/exceptions/Exception.h"

class FinishedException : public Exception {
public:
    FinishedException(): Exception("Execution has been finished") {};
};

class IterationsLimitException : public Exception {
public:
    IterationsLimitException(): Exception("Iteration limit has bean reached") {};
};

#endif //LABA3_1_STOPEXCEPTION_H
