#ifndef LABA3_1_OPTIONAL_H
#define LABA3_1_OPTIONAL_H

template <class T>
class Optional {
private:
    T _value;
    bool _hasValue;

public:
    Optional() {
        _hasValue = false;
    }

    Optional(const T &value) {
        _value = value;
        _hasValue = true;
    }

    bool hasValue() {
        return _hasValue;
    }

    T getValue() {
        return _value;
    }
};

#endif //LABA3_1_OPTIONAL_H
