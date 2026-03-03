// ecosys.cpp

#include <math.h>
#include <stdlib.h>
#include "Creature.hpp"
#include "Grazer.hpp"
#include "BitGrid.hpp"
#include "..\srcpool\common.h"

int   	  NEW_FOOD = 50;
int		  MCYCLE 	 = 20;
FoodGrid * GrazerFood;
Grazer   * G;

int Initialize( HDC hDC, LPRECT rect, int initcount );
int LifeCycle( HDC hDC, LPRECT rect );

int Initialize( HDC hDC, LPRECT rect, int initcount )
	{
	int MaxX, MaxY;

	MaxX = rect->right - rect->left + 1;
	MaxY = rect->bottom - rect->top + 1;

	srand(unsigned(time(NULL)));

	GrazerFood = new FoodGrid(MaxX,MaxY);

	Grazer::SetRegion(GrazerFood,MaxX,MaxY);


	int i,x,y;

	for(i = 0; i < initcount; ++i)
		{
		x = RandVal(MaxX);
		y = RandVal(MaxY);
		G = new Grazer(hDC,x,y);
		if(G == NULL)
			throw "Error: Init Grazers.";
		}
	for(i = 0; i < 4000; i++)
		{
		do
			{
			x = RandVal(MaxX);
			y = RandVal(MaxY);
			}
		while(GrazerFood->IsSet(x,y));

		GrazerFood->Include(x,y);

		SetPixel(hDC, x, y, RGB( 0, 255, 0 ));
		}
	return 0;
}

int LifeCycle( HDC hDC, LPRECT rect )
	{
	int 	  	 MaxX, MaxY;
	int 	    cycle,move,new_food,x,y,i;
	double 	 r = 2.0 * 3.1415926 / MCYCLE;
	Creature  * C;

	// RAW DATA DUMP
	FILE *fp;
	fp = fopen( "ecosys.raw", "w" );
	fprintf( fp, "Ecosys  2\n" );

	MaxX = rect->right - rect->left + 1;
	MaxY = rect->bottom - rect->top + 1;

	Grazer :: MaxX = MaxX;
	Grazer :: MaxY = MaxY;

	cycle = move = 0;
	new_food = NEW_FOOD;

	while( Grazer::Population() > 0 )
		{
		Creature :: CList.GoToHead();

		while(1)
			{
			if( GetInputState() )
				{
				// RAW DATA DUMP
				fclose( fp );

				Grazer::Empty();
				delete  GrazerFood;
				return 0;
				}

			C = (Creature *)Creature :: CList.Examine();
			if(NULL == C)
				break;

			Creature :: CList.GoNext();

			if(C -> Move())
				delete (Grazer *)C;
			}
		for(i = 0; i < new_food; ++i)
			{
			do
				{
				x = RandVal(MaxX);
				y = RandVal(MaxY);
				}
			while(GrazerFood -> IsSet(x,y));

			GrazerFood->Include(x,y);

			SetPixel(hDC,x,y,RGB(0,255,0));
			}
		move ++;
		if( move == MCYCLE ) { move = 0, cycle ++ ;}
		new_food = NEW_FOOD * ( 1.0 - sin( r*move) );

		Gprintf(hDC, 0, 0, "CY: %5d, MV: %4d, FC: %6ld, GC: %4d   ",cycle,move,GrazerFood->Population(),Grazer::Population() );

		// RAW DATA DUMP
		int tm = cycle*MCYCLE+move;
		fprintf( fp, "%d \t%d \t%ld\n", tm, Grazer::Population(), GrazerFood->Population() );
		}

	// RAW DATA DUMP
	fclose( fp );

	Grazer::Empty();
	delete  GrazerFood;

	AfxMessageBox( "Ecosys Corrupted!", MB_OK, 0 );
  
	return 1;
	}

int ecs( HDC hDC, LPRECT rect, int * iPar, float * fPar )
	{
	int c, ret;

	c 	 		= iPar[0];	// Count
	NEW_FOOD = iPar[1];	// Food increase rate 50 default
	MCYCLE	= iPar[4];
	if( MCYCLE <= 0 ) MCYCLE = 1;

	Grazer :: SetValues(iPar[2], iPar[3], fPar[0], fPar[1], fPar[2]);

	if(Initialize( hDC, rect, c ))
		return 0;

	ret = LifeCycle(hDC, rect);

	return ret;
	}


// End of file