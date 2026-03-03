#if !defined(_CONTAINR_HPP)
#define _CONTAINR_HPP 1

#include <afxwin.h>
#include <afxext.h>

class Container
     {
	protected:
		// number of items in this list
		unsigned long Count;

		// pointer to exception handler
		void (* ErrorHandler)();

	public:
		// constructor
		Container();

		// copy constructor
		Container(const Container & c);

		// assignment operator
		void operator = (const Container & c);

		// store an item
		virtual int Store(void * item) = 0;

		// examine an item
		virtual void * Examine() = 0;

		// retrieve an item
		virtual void * Retrieve() = 0;

		// remove all items from a list
		virtual void Empty() = 0;

		// return number of items in exception handler
		unsigned long GetCount()
		{
			return Count;
			}

		// set function for exception handler
		void AssignHandler(void (*userHandler)())
		{
			ErrorHandler = userHandler;
		}
	};
#endif
