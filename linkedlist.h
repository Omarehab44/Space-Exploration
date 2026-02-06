#ifndef _LINKEDLIST
#define _LINKEDLIST

#include "Node.h"

template <typename T>
class LinkedList
{
private:
	Node<T>* Head;
public:


	LinkedList()
	{
		Head = nullptr;
	}

	~LinkedList()
	{
		DeleteAll();
	}

	void PrintList()	const
	{
		cout << "\nprinting list contents:\n\n";
		Node<T>* p = Head;

		while (p)
		{
			cout << "[ " << p->getItem() << " ]";
			cout << "--->";
			p = p->getNext();
		}
		cout << "NULL\n";
	}

	void InsertBeg(const T& data)
	{
		Node<T>* R = new Node<T>(data);
		R->setNext(Head);
		Head = R;

	}

	void DeleteAll()
	{
		Node<T>* P = Head;
		while (Head)
		{
			P = Head->getNext();
			delete Head;
			Head = P;
		}
	}




	void InsertEnd(const T& data) {


		Node<T>* p = Head;
		while (p->getNext())
		{
			p = p->getNext();
		}
		Node<T>* newnode = new Node<T>;
		newnode->setItem(data);
		p->setNext(newnode);
	}


	bool Find(int Key)
	{
		bool found = false;
		Node<T>* p = Head;
		while (p != nullptr)
		{
			if (p->getItem() == Key)
			{
				found = true;
			}
			p = p->getNext();
		}
		return found;
	}





	int CountOccurance(const T& value);


	void DeleteFirst();



	void DeleteLast();

	bool DeleteNode(const T& value)
	{
		bool found = false;
		Node<T>* temp = Head;
		Node<T>* prev = nullptr;
		while (temp != nullptr)
		{
			if (temp->getItem() == value)
			{
				if (prev == nullptr)
				{
					Head = Head->getNext();
					delete temp;
					found = true;
					break;
				}
				prev->setNext(temp->getNext());
				found = true;
				break;
			}
			prev = temp;
			temp = temp->getNext();
		}
		return found;
	}


	bool DeleteNodes(const T& value);


	void Merge(const LinkedList& L);

	void Reverse();


};

#endif	

