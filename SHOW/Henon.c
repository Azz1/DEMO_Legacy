/*
 * Henon.c
 */

#include <windows.h>
#include <math.h>
#include "..\srcpool\mat.h"

int Henon( HDC hDC, LPRECT rect, int times, double csx, double csy, double cex, double cey )
	{
	int i,j,k;
	double a, b, x, y, x0, y0, ratex, ratey;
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

			a = csx + i/ratex;
			b = csy + j/ratey;
			x0 = y0 = 1.0;

			for( k = 0; k <= times; k ++ )
				{
				x = 1.0 - a * x0 * x0 + y0;
				y = b * x0;

				c =  RGB( (k*(k+2))%256, (k*k)%256, (k*(times-k))%256 );
				if( fabs( x ) >= 3 || fabs( y ) >= 3 )
					{
					f = c;
					break;
					}
				else
					{
					f = RGB(0,0,0);
					}
				x0 = x;
				y0 = y;
				}
			SetPixel( hDC, rect->left + i, rect->bottom - j, f );
			}
	return 1;
	}

/* End of file */

