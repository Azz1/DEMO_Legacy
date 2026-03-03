/*
 * Jout.c
 */

#include <windows.h>
#include <stdlib.h>
#include <time.h>
#include "..\srcpool\mat.h"

#define COUNT	30000

static  long    i = 0;
static	int     p = 100;

static double fnm( double x, double y, double cx, double cy )
	{
	return ( x + cx ) * ( x + cx ) + ( y + cy ) * ( y + cy );
	}

void sqrz( double a, double b, double * x, double * y )
	{
	double theta;

	if( a > FPS )
		theta = atan( b/a );
	else if( a < -FPS )
		theta = atan( b/a ) + PI;
	else
		{
		if( b >= 0.0 )
			theta = PI/2;
		else
			theta = -PI/2;
		}

	* x = sqrt( sqrt( a * a + b * b ) ) * cos( theta/2 );
	* y = sqrt( sqrt( a * a + b * b ) ) * sin( theta/2 );
	}

int Julia_out( HDC hDC, LPRECT rect, double cx, double cy, double csx, double csy, double cex, double cey )
	{
	double  a, b, x, y, ratex, ratey;

	srand((unsigned)time(NULL));

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	a = 1 + 4 * cx;
	b = 4 * cy;

	sqrz( a, b, & x, & y );

	if( fabs( 1 + x ) >= fabs( 1 - x ) )
		{
		x = ( 1 - x ) / 2;
		y = - y / 2;
		}
	else
		{
		x = ( 1 + x ) / 2;
		y /= 2;
		}

	i = 0L;
	p = 100;

	SetPixel( hDC, rect->left + ( x - csx ) * ratex, rect->bottom - ( y - csy ) * ratey, RGB(255, 0, 255) );

	do
		{
		if( GetInputState() )
			return 0;

		a = x + cx;
		b = y + cy;
		sqrz( a, b, & x, & y );

		SetPixel( hDC, rect->left + ( x - csx ) * ratex, rect->bottom - ( y - csy ) * ratey, RGB(255, 0, 255) );
		SetPixel( hDC, rect->left + ( -x - csx ) * ratex, rect->bottom - ( -y - csy ) * ratey, RGB(255, 0, 255) );

		if( fnm( x, y, cx, cy ) > fnm( -x, -y, cx, cy ) )
			{
			x = -x;
			y = -y;
			}
		if( rand() % 1000 < p )
			{
			x = -x;
			y = -y;
			}
		} while( i ++ < COUNT );

	return 1;
	}



/* End of file */
