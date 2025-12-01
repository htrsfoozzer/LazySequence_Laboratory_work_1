#ifndef LABA2_EXCEPTION_H
#define LABA2_EXCEPTION_H

#include <utility>

#include "exception"
#include "string"

class Exception: public std::exception {
public:
    explicit Exception(std::string  message): message{std::move(message)} {}

    const char* what() const noexcept override {
        return message.c_str();
    }
private:
    std::string message;
};

#endif //LABA2_EXCEPTION_H
