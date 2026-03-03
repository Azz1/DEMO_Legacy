// Creature.cpp

#include "Creature.hpp"

// init static members
HDC      Creature::hDC;
WorkList Creature::CList;

// constructor
Creature :: Creature(HDC hdc, int e,int x,int y)
	{
	hDC     = hdc;
	Energy 	= e;
	Age    	= 0;
	AgeRep	= 0;
	PosX	= x;
	PosY	= y;

	// add creature to list
	if(CList.Store(this))
		{
		AfxMessageBox( (LPSTR)"Error: Creature can not be add to list.", MB_OK );
		}
	}

void Creature :: Empty()
	{
	CList.Empty();
	}

// End of file
