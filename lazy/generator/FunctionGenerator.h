#ifndef LABA3_1_FUNCTIONGENERATOR_H
#define LABA3_1_FUNCTIONGENERATOR_H

#include "Generator.h"
//todo генератор конечной нужно сделать два генератора для конечной и бесконечной последовательности
template <class T>
class FunctionGenerator : public IGenerator<T> {
private:
    std::function<T()> generatorFunc;
    bool infinite;

public:
    explicit FunctionGenerator(std::function<T()> func, bool isInfinite = true) {
        generatorFunc = func;
        infinite = isInfinite;
    }

    T generate() override {
        return generatorFunc();
    }

    bool hasNext() const override {
        return infinite;
    }
    std::unique_ptr<IGenerator<T>> clone() const override {
        return std::make_unique<FunctionGenerator>(generatorFunc, infinite);
    }
};

#endif //LABA3_1_FUNCTIONGENERATOR_H
