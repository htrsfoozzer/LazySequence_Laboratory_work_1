#ifndef CARDINAL_H
#define CARDINAL_H

#include "../utils/exceptions/Exception.h"
#include <iostream>
#include <string>

class Ordinal {
private:
    bool _isFinite;
    size_t finiteValue;

public:
    Ordinal(size_t value) : _isFinite(true), finiteValue(value) {}

    Ordinal() : _isFinite(false), finiteValue(0) {}

    Ordinal(const Ordinal& other) : _isFinite(other._isFinite), finiteValue(other.finiteValue) {}

    bool isFinite() const { return _isFinite; }

    bool isInfinite() const { return !_isFinite; }

    size_t getFiniteValue() const {
        if (!_isFinite) {
            throw Exception("Cannot get finite value of infinite cardinal");
        }
        return finiteValue;
    }

    bool operator==(const Ordinal& other) const {
        if (_isFinite != other._isFinite) return false;
        if (_isFinite) return finiteValue == other.finiteValue;
        return true;
    }

    bool operator!=(const Ordinal& other) const {
        return !(*this == other);
    }

    bool operator<(const Ordinal& other) const {
        if (isInfinite() && other._isFinite) return false;
        if (_isFinite && !other._isFinite) return true;
        if (_isFinite && other._isFinite) return finiteValue < other.finiteValue;
        return false;
    }

    bool operator>(const Ordinal& other) const {
        return other < *this;
    }

    bool operator<=(const Ordinal& other) const {
        return *this < other || *this == other;
    }

    bool operator>=(const Ordinal& other) const {
        return *this > other || *this == other;
    }

    Ordinal operator+(const Ordinal& other) const {
        if (isInfinite() || other.isInfinite()) {
            return Ordinal();
        }
        return Ordinal(finiteValue + other.finiteValue);
    }

    Ordinal operator+(size_t value) const {
        if (isInfinite()) {
            return Ordinal();
        }
        return Ordinal(finiteValue + value);
    }

    Ordinal operator-(const Ordinal& other) const {
        if (isInfinite()) {
            if (other.isInfinite()) {
                throw Exception("Undefined operation: infinity - infinity");
            }
            return Ordinal();
        }
        if (other.isInfinite()) {
            throw Exception("Cannot subtract infinity from finite value");
        }
        if (finiteValue < other.finiteValue) {
            throw Exception("Negative value in cardinal subtraction");
        }
        return Ordinal(finiteValue - other.finiteValue);
    }

    void operator++() {
        if (!isInfinite()) {
            finiteValue++;
        }
    }

    void operator--() {
        if (!isInfinite()) {
            finiteValue--;
        }
    }

    std::string toString() const {
        if (isInfinite()) {
            return "∞";
        }
        return std::to_string(finiteValue);
    }

    friend std::ostream& operator<<(std::ostream& os, const Ordinal& cardinal) {
        os << cardinal.toString();
        return os;
    }
};

#endif //CARDINAL_H
