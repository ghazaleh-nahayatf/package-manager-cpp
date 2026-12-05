#pragma once
#include "LinkedList.h"

template <typename T>
class Queue
{
private:
    LinkedList<T> list;

public:
    void enqueue(const T &value)
    {
        list.addLast(value);
    }

    T dequeue()
    {
        return list.removeFirst();
    }

    T front()
    {
        return list.getFirst();
    }

    bool isEmpty() { return list.isEmpty(); }

    int getSize() { return list.getSize(); }
};