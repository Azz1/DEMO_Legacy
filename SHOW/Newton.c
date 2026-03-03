/*
 * Newton.c
 */

#include <windows.h>
#include <math.h>
#include "..\srcpool\mat.h"

#define  EPTH	0.0001

static double fnm( double x, double y )
	{
	return x*x + y*y;
	}


int Newton( HDC hDC, LPRECT rect, int times, double csx, double csy, double cex, double cey )
	{
	int i,j,k;
	double  x, y, nx, ny, fm, ratex, ratey;
	COLORREF f;

	if( fabs(cex - csx) < FPS || fabs(cey - csy) < FPS )
		return 0;

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	for( i = 0; i < rect->right-rect->left+1; i ++)
		for( j = 0; j <= rect->bottom-rect->top+1; j ++ )
			{
			if( GetInputState() )
				return 0;

			x = csx + i/ratex;
			y = csy + j/ratey;

			if( fabs(x) < EPTH && fabs(y) < EPTH )
				continue;

			for( k = 1; k <= times; k ++ )
				{
				if( fnm( x-1, y ) < EPTH )
					{
					f =  RGB( (k*(k+2))%256, (k*k)%256, (k*(times-k))%256 );
					break;
					}
				else
					{
					fm = 3 * fnm( x, y ) * fnm( x, y );
					nx = 2 * x/3 + ( x*x - y*y )/fm;
					ny = 2 * y * ( 1.0/3.0 - x/fm );
					x  = nx;
					y  = ny;
					f  = RGB( 0, 0, 0 );
					}
				}
			SetPixel( hDC, rect->left + i, rect->bottom - j, f );
			}
	return 1;
	}

/* End of file */

