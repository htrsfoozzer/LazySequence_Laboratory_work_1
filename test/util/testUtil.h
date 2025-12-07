#ifndef LABA4_TESTUTIL_H
#define LABA4_TESTUTIL_H

#include <iostream>

template<typename T>
void assertEqual(const T& expected, const T& actual, const std::string& message) {
    if (expected != actual) {
        std::cerr << message << " [failed]" << std::endl;
        std::cerr << "Expected: " << expected << std::endl;
        std::cerr << "Actual: " << actual << std::endl << std::endl;
    } else {
        std::cout << message << " [passed]" << std::endl;
        std::cout << "Actual: " << actual << std::endl << std::endl;
    }
}


#endif //LABA4_TESTUTIL_H
