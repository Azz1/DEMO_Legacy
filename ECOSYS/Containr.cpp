#include "Containr.hpp"

// prototypes
static void DefaultHandler();

// default exception handler
static void DefaultHandler()
	{
	AfxMessageBox((LPSTR)"Container Error: Memory allocation failure!", MB_OK );
	}

// constructor
Container::Container()
	{
	Count = 0;
	ErrorHandler = DefaultHandler;
	}

// copy constructor
Container::Container(const Container &c)
	{
	Count = c.Count;
	ErrorHandler = c.ErrorHandler;
	}

// assignment operator
void Container::operator = (const Container &c)
	{
	Count = c.Count;
	ErrorHandler = c.ErrorHandler;
	}
