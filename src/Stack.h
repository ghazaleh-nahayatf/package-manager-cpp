#pragma once
#include "LinkedList.h"

template <typename T>
class Stack
{
private:
    LinkedList<T> lists;

public:
    T getTop() const
    {
        return lists.getFirst();
    }
    void push(const T &value)
    {
        lists.addFirst(value);
    }
    T pop()
    {
        return lists.removeFirst();
    }
    bool isEmpty() const
    {
        return lists.isEmpty();
    }
    int getSize() const
    {
        return lists.getSize();
    }
};