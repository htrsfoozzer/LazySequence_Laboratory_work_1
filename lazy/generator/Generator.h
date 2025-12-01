#ifndef LABA3_1_GENERATOR_H
#define LABA3_1_GENERATOR_H

#include <iostream>
// у генератора 2 функции есть ли следующий и дай

template <class T>
class IGenerator {
public:
    virtual ~IGenerator() = default;
    virtual T generate() = 0;
    virtual bool hasNext() const = 0;
    virtual std::unique_ptr<IGenerator> clone() const = 0;
};

#endif //LABA3_1_GENERATOR_H
