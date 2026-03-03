#if !defined(_WORKLIST_HPP)
#define _WORKLIST_HPP   1

#include "DblList.hpp"

class WorkList:public DoublyLinkedList
     {
	public:
		DListNode * Current;    // currently selected node in the list

		//constructor
		WorkList();

		// copy constructor
		WorkList(const WorkList &w1);

		// assignment operator
		void operator = (const WorkList &w1);

		// store an item
		virtual int Store(void * item);

		// examine an item
		virtual void * Examine();

		// read and remove an item
		virtual void * Retrieve();

		// insert an item from the list
		virtual int Insert(void * item);

		// delete an item from the list
		virtual int Delete(void * item);

		// go to head of list
		virtual  void GoToHead();

		// go to end of list
		virtual  void GoToTail();

		// go to next item in list
		virtual  void GoNext( );
		virtual  int GoNext( int n, int close );

		// go to previous item in list
		virtual  void GoPrev( );
		virtual  int GoPrev( int n, int close );
		};
#endif
