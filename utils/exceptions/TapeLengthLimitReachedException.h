#ifndef LABA3_1_TAPELENGTHLIMITREACHEDEXCEPTION_H
#define LABA3_1_TAPELENGTHLIMITREACHEDEXCEPTION_H

#include "Exception.h"

class TapeLengthLimitReachedException: public Exception {
public:
    TapeLengthLimitReachedException(): Exception("Tape length limit reached!") {};
};


#endif //LABA3_1_TAPELENGTHLIMITREACHEDEXCEPTION_H
