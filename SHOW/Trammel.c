/* Trammel.c */

#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "..\srcpool\common.h"
#include "..\srcpool\mat.h"

int Trammel( HDC hDC, LPRECT rect, int n, int s, int k )
{
	HANDLE savePen;
	int    i, j, dx, dy;
	double x, y, x1, y1, ax, ay, bx, by,
			 r, d, t, dt, dl, sum, sld;

	dx  = (double)( rect->right - rect->left + 1 ) / (double)2.5;
	dy  = ( rect->bottom - rect->top + 1 ) / 2;

	r   = (double)dx / 5.0;
	d   = 2.0 * r;
	dt  = 2.0 * PI / (double)n;
	i   = 0;
	t   = ax = ay = sum = 0.0;


	while( i ++ <= n )
	{
	if( GetInputState() )
		return 1;

	x = r * ( cos(t) - cos(s*t) );
	y = r * ( sin(t) + sin(s*t) );

	for( j=0; j<k; j++ )
		{
		x1 = x*cos(t) + y*sin(t);
		y1 = - x*sin(t) + y*cos(t) + 2.0*r*sin(t);

		x  = x1;
		y  = y1;
		}

	bx   = x1;
	by   = y1;
	dl   = sqrt( (bx-ax)*(bx-ax) + (by-ay)*(by-ay) );
	sum += dl;
	ax   = bx;
	ay   = by;

	savePen = SelectObject(hDC, CreatePen(PS_SOLID, 1, RGB( 255, 0, 255 )));
	SetROP2( hDC, R2_COPYPEN );

	if( i == 1 )
		MoveToEx( hDC, dx + bx, dy + by, NULL );
	else
		LineTo( hDC, dx + bx, dy + by );

	DeleteObject(SelectObject(hDC,savePen));

	t += dt;
	}

	sld = sum/d;

	Gprintf( hDC, 0, 0, "SUM = %.3f, SLD = %.3f", sum, sld );
	return 0;
}


/* End of file */

