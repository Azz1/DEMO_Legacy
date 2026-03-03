#include "Dbllist.hpp"
#include <stddef.h>

void DoublyLinkedList::Copy(const DoublyLinkedList &d1)
	{
	Head = NULL;
	Tail = NULL;

	DListNode * temp = d1.Head;

	while(temp != NULL)
		{
		if(Tail == NULL)
			{
			Tail = new DListNode;

			if(Tail == NULL)
				ErrorHandler();

			Head = Tail;

			Tail->Next = NULL;
			Tail->Prev = NULL;
			Tail->DataPtr = temp -> DataPtr;
			}
		else
			{
			Tail->Next = new DListNode;

			if(Tail->Next == NULL)
				ErrorHandler();

			Tail->Next->Next = NULL;
			Tail->Next->Prev = Tail;
			Tail->Next->DataPtr = temp->DataPtr;

			Tail = temp->Next;
			}
		}
	}
// assignment constructor
void DoublyLinkedList::operator=(const DoublyLinkedList &d1)
	{
	this->Empty();
	Count = d1.Count;
	Copy(d1);
	}

// destructor
DoublyLinkedList::~DoublyLinkedList()
	{
	this->Empty();
	}

// remove all items from a list
void DoublyLinkedList::Empty()
	{
	DListNode * temp , * hold;
	temp = Head;
	while(temp != NULL)
		{
		hold = temp -> Next;
		delete temp;
		temp = hold;
		}
	Head = Tail = NULL;
	Count = 0;
	}



// End of file
