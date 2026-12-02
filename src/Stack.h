#pragma once
#include "LinkedList.h"

template <typename T>
class Stack
{
private:
    LinkedList<T> lists;

public:
    T getTop()
    {
        return lists.getFirst();
    }
    void push(value)
    {
        lists.addFirst(value);
    }
    T pop()
    {
        return lists.removeFirst();
    }
    bool isEmpty()
    {
        return lists.isEmpty();
    }
    int getSize()
    {
        return lists.getSize();
    }
};