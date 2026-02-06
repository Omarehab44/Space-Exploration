


#ifndef LINKED_QUEUE_
#define LINKED_QUEUE_


#include "Node.h"
#include "QueueADT.h"
#include <iostream>
using namespace std;

template <typename T>
class LinkedQueue :public QueueADT<T>
{
private:
	Node<T>* backPtr;
	Node<T>* frontPtr;
	int count=0;
public:
	LinkedQueue();
	bool isEmpty() const;
	bool enqueue(const T& newEntry);
	bool dequeue(T& frntEntry);
	bool peek(T& frntEntry)  const;
	void print() const;
	int getcount() const;
	void Print(int n) const;
	~LinkedQueue();
};


template <typename T>
LinkedQueue<T>::LinkedQueue()
{
	backPtr = nullptr;
	frontPtr = nullptr;

}

template <typename T>
bool LinkedQueue<T>::isEmpty() const
{
	return (frontPtr == nullptr);
}



template <typename T>
bool LinkedQueue<T>::enqueue(const T& newEntry)
{
	Node<T>* newNodePtr = new Node<T>(newEntry);

	if (isEmpty())
		frontPtr = newNodePtr;
	else
		backPtr->setNext(newNodePtr);

	backPtr = newNodePtr;
	count++;
	return true;
}







template <typename T>
bool LinkedQueue<T>::dequeue(T& frntEntry)
{
	if (isEmpty())
		return false;

	Node<T>* nodeToDeletePtr = frontPtr;
	frntEntry = frontPtr->getItem();
	frontPtr = frontPtr->getNext();

	if (nodeToDeletePtr == backPtr)
		backPtr = nullptr;
	count--;


	delete nodeToDeletePtr;

	return true;
}

template <typename T>
void LinkedQueue<T>::print() const
{

	Node<T>* p = frontPtr;
	while (p)
	{
		cout << p->getItem() << " ";
		p = p->getNext();
	}
	cout << endl;
}
template <typename T>
 void LinkedQueue<T>::Print(int n) const              // I made it for the requests list to print only the first 10 elements as mentioned in the project document
{

	if (n <= 0) {
		cout << endl;
		return;
	}

	Node<T>* p = frontPtr;
	int i = 0;
	bool first = true;
	while (p && i < n)
	{
		if (!first) cout << ", ";
		cout << p->getItem();
		first = false;
		p = p->getNext();
		++i;
	}
	if (p)
		cout << " ...";
	cout << endl;
}





template <typename T>
bool LinkedQueue<T>::peek(T& frntEntry) const
{
	if (isEmpty())
		return false;

	frntEntry = frontPtr->getItem();
	return true;

}
template <typename T>
int LinkedQueue<T>::getcount() const { return count; }


template <typename T>
LinkedQueue<T>::~LinkedQueue()
{

	/*cout << "\nStarting LinkedQueue destructor...";
	cout << "\nFreeing all nodes in the queue...";*/


	T temp;
	while (dequeue(temp));

	/*cout << "\n Is LinkedQueue Empty now?? ==> " << isEmpty();
	cout << "\nEnding LinkedQueue destructor..." << endl;*/
}

#endif
