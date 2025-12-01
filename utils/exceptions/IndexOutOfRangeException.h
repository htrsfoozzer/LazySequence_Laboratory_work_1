#ifndef LABA2_INDEXOUTOFRANGEEXCEPTION_H
#define LABA2_INDEXOUTOFRANGEEXCEPTION_H

#include "Exception.h"

class IndexOutOfRangeException: public Exception {
public:
    IndexOutOfRangeException(): Exception("Index out of range!") {};
};

#endif //LABA2_INDEXOUTOFRANGEEXCEPTION_H
