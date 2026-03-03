// fcurve.cpp

#include <time.h>
#include <stdlib.h>
#include "diagram.hpp"

#define COUNT	20000

int Diagram::Fcurve( CDC *dc, LPRECT rect, int s, float d, COLORREF color )
	{
	int  i, k;
	long count;
	double b, x, y, newx, newy;

	fCurve & p = l[s];
	int n = p.GetSize();

	mVector<float>  a(n), c(n), e(n), ff(n);

	b = p[n-1][0] - p[0][0];

	for( i = 1; i <= n-1; i++ )
		{
		a[i] = ( p[i][0] - p[i-1][0] ) / b;
		e[i] = ( p[n-1][0] * p[i-1][0] - p[0][0] * p[i][0] ) / b;
		c[i] = ( p[i][1] - p[i-1][1] - d * ( p[n-1][1] - p[0][1] ) ) / b;
		ff[i] = ( p[n-1][0] * p[i-1][1] - p[0][0] * p[i][1]
				 - d * ( p[n-1][0] * p[0][1] - p[0][0] * p[n-1][1] ) ) / b;
		}

	x = p[0][0]; y = p[0][1];
	count = 0L;

	srand((unsigned)time(NULL));

	do
		{
		if( GetInputState() )
			return 0;

		k = rand()%(n-1)+1;
		newx = a[k] * x + e[k];
		newy = c[k] * x + d * y + ff[k];
		x = newx;
		y = newy;

		dc->SetPixel( rect->left+x, rect->bottom-y, color );

		} while ( count ++ < COUNT );

	return 1;
	}

/*
 * End of file
 */