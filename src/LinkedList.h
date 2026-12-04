#pragma once

#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class LinkedList
{
private:
    struct Node
    {
        T data;
        Node *next;

        Node(const T &value)
        {
            data = value;
            next = nullptr;
        }
    };

    Node *head;
    Node *tail;
    int size;

public:
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    LinkedList(const LinkendList &other)
    {
        head = nullptr;
        tail = nullptr;
        size = 0;
        Node *current = other.head;

        while (current != nullptr)
        {
            addLast(current->data);
            current = current->next;
        }
    }

    LinkedList &operator=(const LinkedList &other)
    {
        if (this == &other)
        {
            return *this;
        }

        clear();

        Node *current = other.head;

        while (current != nullptr)
        {
            addLast(current->data);
            current = current->next;
        }

        return *this;
    }

    void addFirst(const T &value)
    {
        Node *newNode = new Node(value);

        newNode->next = head;
        head = newNode;

        if (tail == nullptr)
        {
            tail = newNode;
        }

        size++;
    }

    void addLast(const T &value)
    {
        Node *newNode = new Node(value);

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        size++;
    }

    T removeFirst()
    {
        if (isEmpty())
        {
            throw out_of_range("Cannot remove from an empty list");
        }

        Node *temp = head;
        T value = temp->data;

        head = head->next;

        if (head == nullptr)
        {
            tail = nullptr;
        }

        delete temp;
        size--;

        return value;
    }

    T removeLast()
    {
        if (isEmpty())
        {
            throw out_of_range("Cannot remove from an empty list");
        }

        Node *temp = tail;
        T value = tail->data;

        if (head == tail)
        {
            head = nullptr;
            tail = nullptr;
        }
        else
        {
            Node *current = head;

            while (current->next != tail)
            {
                current = current->next;
            }

            tail = current;
            tail->next = nullptr;
        }

        delete temp;
        size--;

        return value;
    }

    bool isEmpty() const
    {
        return size == 0;
    }

    int getSize() const
    {
        return size;
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        size = 0;
    }

    T getFirst() const
    {
        if (isEmpty())
        {
            throw out_of_range("List is empty");
        }
        else
            return head->data;
    }
    T &getAt(int index)
    {
        if (index < 0 || index >= size)
        {
            throw std::out_of_range("Index out of range");
        }

        Node *current = head;

        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        return current->data;
    }
    const T &getAt(int index) const
    {
        if (index < 0 || index >= size)
            throw out_of_range("Index out of range");

        Node *current = head;

        for (int i = 0; i < index; i++)
        {
            current = current->next;
        }

        return current->data;
    }
    T removeAt(int index)
    {
        if (index < 0 || index >= size)
        {
            throw out_of_range("Index out of range");
        }

        Node *current = head;
        Node *previous = nullptr;

        for (int i = 0; i < index; i++)
        {
            previous = current;
            current = current->next;
        }

        if (previous == nullptr)
        {
            head = current->next;
        }
        else
        {
            previous->next = current->next;
        }

        if (current == tail)
        {
            tail = previous;
        }

        T value = current->data;
        delete current;
        size--;

        return value;
    }
    ~LinkedList()
    {
        clear();
    }

    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;
};