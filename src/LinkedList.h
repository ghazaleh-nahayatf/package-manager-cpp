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

    bool isEmpty()
    {
        return size == 0;
    }

    int getSize()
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

    T getFirst()
    {
        if (isEmpty())
        {
            throw out_of_range("Cannot remove from an empty list");
        }
        else
            return head->data;
    }
    ~LinkedList()
    {
        clear();
    }

    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;
};