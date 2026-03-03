#include "WorkList.hpp"
#include <stddef.h>

// constructor
WorkList::WorkList():DoublyLinkedList()
	{
	Current = NULL;
	}

// copy constructor
WorkList::WorkList(const WorkList &w1):DoublyLinkedList(w1)
	{
	}

// assignment operator
void WorkList::operator = (const WorkList &w1)
	{
	DoublyLinkedList::operator = (w1);

	Current = Head;
	}

// store an item
int WorkList::Store(void * item)
	{
	DListNode * new_item;

	new_item = new DListNode;

	if(item == NULL)
		return 1;
	new_item->Prev = NULL;
	new_item->Next = NULL;
	new_item->DataPtr = item;

	if(Head == NULL)
		{
		Head = new_item;
		Tail = new_item;
		Current = new_item;
		}
	else
		{
		Head->Prev = new_item;
		new_item->Next = Head;
		Head = new_item;
		}
	++Count;

	return 0;
	}

// examine an item
void *WorkList::Examine()
	{
	if(Current == NULL)
		return  NULL;
	else
		return  Current->DataPtr;
	}

// read and remove an item
void * WorkList::Retrieve()
	{
	void * value = Examine();
	Delete(value);
	return  value;
	}

// insert an item to the list
int WorkList::Insert(void * item)
	{
	if( Current == Head )
		return Store( item );

	if( Current == NULL || item == NULL)
		return 1;

	DListNode * new_item;

	new_item = new DListNode;
	if( new_item == NULL )
		return 1;

	new_item ->Prev 	= Current -> Prev;
	new_item ->Next 	= Current;
	new_item ->DataPtr 	= item;

	Current -> Prev -> Next = new_item;
	Current -> Prev  	= new_item;

	++Count;

	return 0;
	}

// delete an item from the list
int WorkList::Delete(void * item)
	{
	DListNode *temp;

	temp = Head;

	while(temp != NULL)
		{
		if(temp->DataPtr == item)
			{
			if(temp == Current)
				Current = temp->Next;
			if(temp->Prev == NULL)
				{
				Head = temp->Next;

				if(Head != NULL)
					Head->Prev = NULL;

				if(temp->Next == NULL)
					Tail = NULL;
				}
			else
				{
				temp->Prev->Next = temp->Next;

				if(temp->Next == NULL)
					Tail = temp->Prev;
				else
					temp->Next->Prev = temp->Prev;
				}
			delete temp;

			--Count;

			return 0;
			}
		temp = temp->Next;
		}
	return 1;
	}

// go to head of list
void WorkList::GoToHead()
	{
	Current = Head;
	}

// go to end of list
void WorkList::GoToTail()
	{
	Current = Tail;
	}

// go to next item in list
int WorkList::GoNext( int n, int close )
	{
	int t = 0;

	while( t < n )
		{
		if( Current == NULL )
			{
			if( !close )
				break;
			else
				{
				Current = Head;
				if( Current == NULL )
					return 0;
				}
			}
		else
			{
			Current = Current->Next;
			if( Current == NULL && close )
				Current = Head;
			}

		t ++;
		}
	return t;
	}

// go to prev item in list
int WorkList::GoPrev( int n, int close )
	{
	int t = 0;

	while( t < n )
		{
		if( Current == NULL )
			{
			if( !close )
				break;
			else
				{
				Current = Tail;
				if( Current == NULL )
					return 0;
				}
			}
		else
			{
			Current = Current->Prev;
			if( Current == NULL && close )
				Current = Tail;
			}
		t ++;
		}
	return t;
	}

void WorkList::GoNext()
	{
	if( Current != NULL )
		Current = Current->Next;
	}

void WorkList::GoPrev()
	{
	if( Current != NULL )
		Current = Current->Prev;
	}

// End of file


