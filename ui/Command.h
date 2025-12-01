#ifndef LABA4_COMMAND_H
#define LABA4_COMMAND_H

#include "string"
#include "../collection/array/Array.h"

class Command {
public:
    std::string operation;
    Array<std::string> optional;
};

#endif //LABA4_COMMAND_H
