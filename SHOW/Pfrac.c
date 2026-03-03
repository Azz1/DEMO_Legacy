/*
 * pfrac.c
 */

#include <windows.h>
#include <math.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#define  COUNT	30000L

static float    *a, *b, *c, *d, *e, *f;
static int      *p;

void gen( int i, double * x, double * y )
	{
	double u;

	u = a[i]*(*x) + b[i]*(*y) + e[i];
	*y = c[i]*(*x) + d[i]*(*y) + f[i];
	*x = u;

	}

int Frac( HDC hDC, LPRECT rect, double csx, double csy, double cex, double cey, float Data[6][5], int *pa )
	{
	int  v;
	long i;
	double x = 0.0, y = 0.0;
	double ratex, ratey;

	a = Data[0]; b = Data[1]; c = Data[2];
	d = Data[3]; e = Data[4]; f = Data[5];
	p = pa;

	i = 0L;
	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	srand((unsigned)time(NULL));
	do
		{
		v = rand()%100;
		if( v < p[0] )
			gen( 0, &x, &y );
		else if( v < p[0]+p[1] )
			gen( 1, &x, &y );
		else if( v < p[0]+p[1]+p[2] )
			gen( 2, &x, &y );
		else if( v < p[0]+p[1]+p[2]+p[3] )
			gen( 3, &x, &y );
		else
			gen( 4, &x, &y );

		SetPixel( hDC, rect->left+(x-csx)*ratex,
			       rect->bottom-(y-csy)*ratey,
			       RGB( rand()%256,
				    rand()%256,
				    rand()%256 ) );
		if( GetInputState() )
			return 0;

		}while( i++ < COUNT );
	return 1;
	}

/* End of file */
