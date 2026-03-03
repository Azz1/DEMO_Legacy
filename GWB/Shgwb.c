/* shgwb.c                                                              */
/* display methods                                                      */

#include "gwb.h"

void sline( HDC hDC, LPRECT rect, vector p1, vector p2 )
	{
	vector t1, t2;

	if(trans( p1, t1 ))
		if(trans( p2, t2 ))
			{
			MoveToEx( hDC, rect->left+t1[0], rect->bottom-t1[1], NULL );
			LineTo( hDC, rect->left+t2[0], rect->bottom-t2[1] );
			}
	}

void OutLine( HDC hDC, LPRECT  rect, int op )
	{
	Solid    * s;
	Edge     * e;

	s = firsts;
	while( s != NULL )
		{
		e = s -> sedges;
		while( e != NULL )
			{
			if( GetInputState() )
				return;

			sline( hDC, rect, e -> he1 -> vex -> vcoord, e -> he2 -> vex -> vcoord );
			e = e -> nexte;
			}
		s = s -> nexts;
		}
	}

int GwbShow( HDC hDC, LPRECT rect, int op )
	{
	HANDLE  savePen;

	savePen = SelectObject(hDC, CreatePen(PS_SOLID, 1, RGB( 255, 255, 0 )));
	SetROP2( hDC, R2_COPYPEN );

	OutLine( hDC, rect, op );

	DeleteObject(SelectObject(hDC,savePen));
	return 1;
	}

/* End od file */
