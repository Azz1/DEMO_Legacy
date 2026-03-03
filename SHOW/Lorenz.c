/*
 * lorenz.c
 */

#include "..\srcpool\3d.h"

#define  COUNT  10000L

static vector   v = { 10.0, 10.0, 10.0 };
static vector   p0, p1;
static double   t = 0.01;
static double   delta, R, b;

double f( double x, double y, double z )
	{
	return -delta * ( x - y );
	}

double g( double x, double y, double z )
	{
	return R * x - y - x * z;
	}

double h( double x, double y, double z )
	{
	return x * y - b * z;
	}

void setRGB( vector v, int * rc, int * gc, int * bc )
	{
	double d1, d2;

	if( R > 1.0 )
		{
		d1 = dist( v, p0 )*8.0*256/500 - 20;
		d2 = dist( v, p1 )*8.0*256/500 - 20;
		d1 = ( d1 < d2 ) ? d1 : d2;

		* rc = (int)((270 - d1)*(255-d1)/255);
		* gc = (int)((255 - d1)*(255-d1)/350);
		* bc = (int)(d1*(255-d1)/60);
		}
	}

void getv( vector v )
	{
	double K1, K2, K3, K4, M1, M2, M3, M4, N1, N2, N3, N4;

	K1 = t * f( v[0], v[1], v[2] );
	M1 = t * g( v[0], v[1], v[2] );
	N1 = t * h( v[0], v[1], v[2] );

	K2 = t * f( v[0] + K1/2.0, v[1] + M1/2.0, v[2] + N1/2.0 );
	M2 = t * g( v[0] + K1/2.0, v[1] + M1/2.0, v[2] + N1/2.0 );
	N2 = t * h( v[0] + K1/2.0, v[1] + M1/2.0, v[2] + N1/2.0 );

	K3 = t * f( v[0] + K2/2.0, v[1] + M2/2.0, v[2] + N2/2.0 );
	M3 = t * g( v[0] + K2/2.0, v[1] + M2/2.0, v[2] + N2/2.0 );
	N3 = t * h( v[0] + K2/2.0, v[1] + M2/2.0, v[2] + N2/2.0 );

	K4 = t * f( v[0] + K3, v[1] + M3, v[2] + N3 );
	M4 = t * g( v[0] + K3, v[1] + M3, v[2] + N3 );
	N4 = t * h( v[0] + K3, v[1] + M3, v[2] + N3 );

	v[0] += ( K1 + 2.0 * K2 + 2.0 * K3 + K4 ) / 6.0;
	v[1] += ( M1 + 2.0 * M2 + 2.0 * M3 + M4 ) / 6.0;
	v[2] += ( N1 + 2.0 * N2 + 2.0 * N3 + N4 ) / 6.0;
	}


int Lorenz( HDC hDC, LPRECT rect, double dd, double RR, double bb )
	{
	int    vb, vb1, sx, ey, rc, gc, bc;
	long   i;
	HANDLE savePen;
	vector buf;
	double val;

	delta = dd;
	R     = RR;
	b     = bb;

	i = 0L;
	rc = 255;
	gc = 255;
	bc = 0;

	if( R > 1.0 )
		{
		val = sqrt( b * ( R - 1 ) );
		p0[0] = p0[1] = val;
		p1[0] = p1[1] = -val;
		p0[2] = p1[2] = R - 1;
		}

	sx = rect->left;
	ey = rect->bottom;

	vb = trans( v, buf );
	if( vb ) MoveToEx( hDC, sx + buf[0], ey - buf[1], NULL );

	do
		{
		getv( v );

		vb1 = trans( v, buf );

		setRGB( v, &rc, &gc, &bc );
		savePen = SelectObject(hDC, CreatePen(PS_SOLID, 1, RGB( rc, gc, bc )));
		SetROP2( hDC, R2_COPYPEN );
		if( vb && vb1 )
			LineTo( hDC, sx + buf[0], ey - buf[1] );
		else if( vb1 )
			MoveToEx( hDC, sx + buf[0], ey - buf[1], NULL );
		DeleteObject(SelectObject(hDC,savePen));

		vb = vb1;
		if( GetInputState() )
			return 0;

		} while ( i ++ < COUNT  );

	return 1;
	}


/* End of file */
