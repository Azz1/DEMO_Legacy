/*
 * Mandelbr.c
 */

#include <windows.h>
#include <math.h>
#include "..\srcpool\mat.h"

static double fnre( double x, double y, double u )
	{
	return x*x - y*y - u;
	}

static double fnim( double x, double y, double v )
	{
	return 2*x*y - v;
	}

static double fnm( double x, double y, double u, double v )
	{
	return sqrt( fnre( x, y, u ) * fnre( x, y, u ) + fnim( x, y, v ) * fnim( x, y, v ) );
	}


int Mandel( HDC hDC, LPRECT rect, int times, double csx, double csy, double cex, double cey )
	{
	int i,j,k;
	double u, v, w, x, y, ratex, ratey;
	COLORREF f,c;

	if( fabs(cex - csx) < FPS || fabs(cey - csy) < FPS )
		return 0;

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	for( i = 0; i < rect->right-rect->left+1; i ++)
		for( j = 0; j <= rect->bottom-rect->top+1; j ++ )
			{
			if( GetInputState() )
				return 0;

			u = csx + i/ratex;
			v = csy + j/ratey;
			x = 0.0;
			y = 0.0;

			for( k = 1; k <= times; k ++ )
				{
				c =  RGB( (k*(k+2))%256, (k*k)%256, (k*(times-k))%256 );
				if( fnm( x, y, u, v ) > 3 )
					{
					f = c;
					break;
					}
				else
					{
					w = fnre( x, y, u );
					y = fnim( x, y, v );
					x = w;
					f = RGB(0,0,0);
					}
				}
			SetPixel( hDC, rect->left + i, rect->bottom - j, f );
			}
	return 1;
	}

/* End of file */

