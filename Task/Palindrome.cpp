#include <iostream>
#include <string>
using namespace std;

typedef char ItemType;


class FullStack {};
class EmptyStack {};

template <class ItemType>
class StackType
{
public:
    StackType(int max);
    ~StackType();
    bool IsEmpty() const;
    bool IsFull() const;
    void Push(ItemType newItem);
    void Pop();
    ItemType Top() const;

private:
    int top;
    ItemType* items;
    int maxStack;
};

template <class ItemType>
StackType<ItemType>::StackType(int max)
{
    maxStack = max;
    top = -1;
    items = new ItemType[maxStack];
}

template <class ItemType>
StackType<ItemType>::~StackType()
{
    delete[] items;
}

template <class ItemType>
bool StackType<ItemType>::IsEmpty() const
{
    return (top == -1);
}

template <class ItemType>
bool StackType<ItemType>::IsFull() const
{
    return (top == maxStack - 1);
}

template <class ItemType>
void StackType<ItemType>::Push(ItemType newItem)
{
    if (IsFull())
        throw FullStack();
    top++;
    items[top] = newItem;
}

template <class ItemType>
void StackType<ItemType>::Pop()
{
    if (IsEmpty())
        throw EmptyStack();
    top--;
}

template <class ItemType>
ItemType StackType<ItemType>::Top() const
{
    if (IsEmpty())
        throw EmptyStack();
    return items[top];
}


class FullQueue {};
class EmptyQueue {};

class QueType
{
public:
    QueType(int max);
    ~QueType();
    bool IsEmpty() const;
    bool IsFull() const;
    void Enqueue(ItemType newItem);
    void Dequeue(ItemType& item);

private:
    int front;
    int rear;
    ItemType* items;
    int maxQue;
};

QueType::QueType(int max)
{
    maxQue = max + 1;
    front = maxQue - 1;
    rear = maxQue - 1;
    items = new ItemType[maxQue];
}

QueType::~QueType()
{
    delete[] items;
}

bool QueType::IsEmpty() const
{
    return (rear == front);
}

bool QueType::IsFull() const
{
    return ((rear + 1) % maxQue == front);
}

void QueType::Enqueue(ItemType newItem)
{
    if (IsFull())
        throw FullQueue();
    rear = (rear + 1) % maxQue;
    items[rear] = newItem;
}

void QueType::Dequeue(ItemType& item)
{
    if (IsEmpty())
        throw EmptyQueue();
    front = (front + 1) % maxQue;
    item = items[front];
}
bool IsPalindrome(string text) {
    StackType <char> stack(text.length());
    QueType queue(text.length());

    for (size_t i = 0; i < text.length(); i++) {
        stack.Push(text[i]);
        queue.Enqueue(text[i]);
    }
    bool Palindrome = true;
    char stakay, quey;
    while (!stack.IsEmpty())
    {
        stakay = stack.Top();
        stack.Pop();
        queue.Dequeue(quey);

        if (stakay != quey) {
            Palindrome = false;
            break;
        }

    }
    return Palindrome;