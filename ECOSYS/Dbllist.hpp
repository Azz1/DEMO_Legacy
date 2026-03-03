#if !defined(_DBLIST_HPP)
#define _DBLIST_HPP  1

#include "Containr.hpp"
#include <stddef.h>

struct DListNode
	{
	DListNode * Prev;
	DListNode * Next;
	void * DataPtr;
	};

class DoublyLinkedList:public Container
     {
	protected:

		// pointers to first and last nodes in list
		DListNode * Head;
		DListNode * Tail;

		// duplication method
		void Copy(const DoublyLinkedList & d1);

	public:
		// constructor
		DoublyLinkedList():Container()
			{
			Head = NULL;
			Tail = NULL;
			}

		// copy constructor
		DoublyLinkedList(const DoublyLinkedList & s1)
			{
			Copy(s1);
			}

		// assignment operator
		void operator=(const DoublyLinkedList & d1);

		// destructor
		~DoublyLinkedList();

		// store an item
		virtual int Store(void * item) = 0;

		// examine an item
		virtual void * Examine() = 0;

		// retrieve an item
		virtual void * Retrieve() = 0;

		// remove all items from a list
		virtual void Empty();
		};
#endif
