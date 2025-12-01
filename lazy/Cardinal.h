#ifndef CARDINAL_H
#define CARDINAL_H

#include "../utils/exceptions/Exception.h"
#include <string>

class Cardinal {
private:
    bool _isFinite;
    size_t finiteValue;

public:
    Cardinal(size_t value) : _isFinite(true), finiteValue(value) {}

    Cardinal() : _isFinite(false), finiteValue(0) {}

    Cardinal(const Cardinal& other) : _isFinite(other._isFinite), finiteValue(other.finiteValue) {}

    bool isFinite() const { return _isFinite; }

    bool isInfinite() const { return !_isFinite; }

    size_t getFiniteValue() const {
        if (!_isFinite) {
            throw Exception("Cannot get finite value of infinite cardinal");
        }
        return finiteValue;
    }

    bool operator==(const Cardinal& other) const {
        if (_isFinite != other._isFinite) return false;
        if (_isFinite) return finiteValue == other.finiteValue;
        return true;
    }

    bool operator!=(const Cardinal& other) const {
        return !(*this == other);
    }

    bool operator<(const Cardinal& other) const {
        if (isInfinite() && other._isFinite) return false;
        if (_isFinite && !other._isFinite) return true;
        if (_isFinite && other._isFinite) return finiteValue < other.finiteValue;
        return false;
    }

    bool operator>(const Cardinal& other) const {
        return other < *this;
    }

    bool operator<=(const Cardinal& other) const {
        return *this < other || *this == other;
    }

    bool operator>=(const Cardinal& other) const {
        return *this > other || *this == other;
    }

    Cardinal operator+(const Cardinal& other) const {
        if (isInfinite() || other.isInfinite()) {
            return Cardinal();
        }
        return Cardinal(finiteValue + other.finiteValue);
    }

    Cardinal operator+(size_t value) const {
        if (isInfinite()) {
            return Cardinal();
        }
        return Cardinal(finiteValue + value);
    }

    Cardinal operator-(const Cardinal& other) const {
        if (isInfinite()) {
            if (other.isInfinite()) {
                throw Exception("Undefined operation: infinity - infinity");
            }
            return Cardinal();
        }
        if (other.isInfinite()) {
            throw Exception("Cannot subtract infinity from finite value");
        }
        if (finiteValue < other.finiteValue) {
            throw Exception("Negative value in cardinal subtraction");
        }
        return Cardinal(finiteValue - other.finiteValue);
    }

    std::string toString() const {
        if (isInfinite()) {
            return "∞";
        }
        return std::to_string(finiteValue);
    }

    friend std::ostream& operator<<(std::ostream& os, const Cardinal& cardinal) {
        os << cardinal.toString();
        return os;
    }
};

#endif //CARDINAL_H
