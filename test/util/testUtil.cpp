#include "iostream"
#include "testUtil.h"

void assertTrue(bool condition, const std::string& message) {
    assertEqual(true, condition, message);
}

void assertFalse(bool condition, const std::string& message) {
    assertEqual(false, condition, message);
}
