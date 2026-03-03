/*
 * Julia.c
 */

#include <windows.h>
#include <math.h>
#include "..\srcpool\mat.h"

static float a,b;

static double fnre( double x, double y )
	{
	return x*x - y*y - a;
	}

static double fnim( double x, double y )
	{
	return 2*x*y - b;
	}

static double fnm( double x, double y )
	{
	return sqrt( fnre( x, y ) * fnre( x, y ) + fnim( x, y ) * fnim( x, y ) );
	}


int Julia( HDC hDC, LPRECT rect, int times, double px, double py, double csx, double csy, double cex, double cey )
	{
	int i,j,k;
	double u, x, y, ratex, ratey;
	COLORREF f,c;

	if( fabs(cex - csx) < FPS || fabs(cey - csy) < FPS )
		return 0;

	a = px;
	b = py;

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	for( i = 0; i < rect->right-rect->left+1; i ++)
		for( j = 0; j < rect->bottom-rect->top+1; j ++ )
			{
			if( GetInputState() )
				return 0;

			x = csx + i/ratex;
			y = csy + j/ratey;

			for( k = 1; k <= times; k ++ )
				{
				c =  RGB( (k*(k+2))%256, (k*k)%256, (k*(times-k))%256 );
				if( fnm( x, y ) > 3 )
					{
					f = c;
					break;
					}
				else
					{
					u = fnre( x, y );
					y = fnim( x, y );
					x = u;
					f = RGB( 0, 0, 0 );
					}
				}
			SetPixel( hDC, rect->left + i, rect->bottom - j, f );
			}
	return 1;
	}



/* End of file */
