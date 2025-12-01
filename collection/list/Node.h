#ifndef LABA2_NODE_H
#define LABA2_NODE_H

template <typename T>
class Node {
public:
    T value;
    Node* next;

    Node(T _value) : value(_value), next(nullptr) {}

    Node(T _value, Node* _next) : value(_value), next(_next) {}
};

#endif // LABA2_NODE_H