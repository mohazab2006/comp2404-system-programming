#ifndef LIST_H
#define LIST_H

#include "defs.h"

/*
  Singly linked list class template used as the participants collection.
  Each Node stores a T data pointer and the next node, head is the first node.
  operator+= adds data to the back of the list and can be cascaded.
  convertToArray() copies every element into the given array and sets size.
  The destructor deletes the nodes and the data they point to.
*/
template <class T>
class List
{
  class Node {
    public:
      Node* next;
      T     data;
  };

  public:
    List();
    ~List();
    List<T>& operator+=(T);
    void convertToArray(T*, int&);

  private:
    Node* head;
};

template <class T>
List<T>::List()
{
  head = nullptr;
}

template <class T>
List<T>::~List()
{
  Node* currNode = head;
  Node* nextNode;

  while (currNode != nullptr) {
    nextNode = currNode->next;
    delete currNode->data;
    delete currNode;
    currNode = nextNode;
  }
}

template <class T>
List<T>& List<T>::operator+=(T newData)
{
  if (newData == nullptr)
    return *this;

  Node* newNode = new Node;
  newNode->data = newData;
  newNode->next = nullptr;

  if (head == nullptr) {
    head = newNode;
    return *this;
  }

  Node* currNode = head;
  while (currNode->next != nullptr)
    currNode = currNode->next;

  currNode->next = newNode;
  return *this;
}

template <class T>
void List<T>::convertToArray(T* arr, int& size)
{
  size = 0;
  if (arr == nullptr)
    return;

  for (Node* currNode = head; currNode != nullptr && size < MAX_ARR; currNode = currNode->next) {
    arr[size] = currNode->data;
    ++size;
  }
}

#endif
