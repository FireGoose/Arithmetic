#pragma once

#include <iostream>

template <class T>
class TStack
{
protected:
  T* pMem;
  int memSize;
  int dataCount;
  int top;

  virtual int GetNextIndex(int index)
  {
    return index + 1;
  }

public:
  explicit TStack(int size = 25);
  TStack(const TStack& other);
  ~TStack();

  TStack& operator=(const TStack& other);

  bool IsEmpty() const;
  bool IsFull() const;
  void Push(const T& value);
  T Pop();
  T Peek() const;
  int GetSize() const;
  int GetCapacity() const;
};

template <class T>
TStack<T>::TStack(int size) : memSize(size), dataCount(0), top(-1)
{
  if (size <= 0)
  {
    throw "Invalid stack size";
  }
  pMem = new T[memSize];
}

template <class T>
TStack<T>::TStack(const TStack& other) : memSize(other.memSize),
                                         dataCount(other.dataCount), top(other.top)
{
  pMem = new T[memSize];
  for (int i = 0; i <= top; i++)
  {
    pMem[i] = other.pMem[i];
  }
}

template <class T>
TStack<T>::~TStack()
{
  delete[] pMem;
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack& other)
{
  if (this != &other)
  {
    delete[] pMem;
    memSize = other.memSize;
    dataCount = other.dataCount;
    top = other.top;
    pMem = new T[memSize];
    for (int i = 0; i <= top; i++)
    {
      pMem[i] = other.pMem[i];
    }
  }
  return *this;
}

template <class T>
bool TStack<T>::IsEmpty() const
{
  return dataCount == 0;
}

template <class T>
bool TStack<T>::IsFull() const
{
  return dataCount == memSize;
}

template <class T>
void TStack<T>::Push(const T& value)
{
  if (IsFull())
  {
    throw "Stack overflow";
  }
  top = GetNextIndex(top);
  pMem[top] = value;
  dataCount++;
}

template <class T>
T TStack<T>::Pop()
{
  if (IsEmpty())
  {
    throw "Stack underflow";
  }
  T value = pMem[top];
  top--;
  dataCount--;
  return value;
}

template <class T>
T TStack<T>::Peek() const
{
  if (IsEmpty())
  {
    throw "Stack is empty";
  }
  return pMem[top];
}

template <class T>
int TStack<T>::GetSize() const
{
  return dataCount;
}

template <class T>
int TStack<T>::GetCapacity() const
{
  return memSize;
}