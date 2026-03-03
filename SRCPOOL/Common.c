/*
 * common.c
 */

#include "..\srcpool\common.h"
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

/* Global format text out function */
int  Gprintf( HDC hDC, int x, int y, char far *fmt, ...)
	{
	va_list argptr;
	char str[180];
	int  cnt;

	SetBkColor( hDC, RGB(0,0,0) );
	SetTextColor( hDC, RGB(255,255,255) );

	if( fmt == NULL )
		{
		for( cnt = 0; cnt < 180; cnt ++ )
			str[cnt] = ' ';
		str[179] = '\0';
		cnt = 180;
		}
	else
		{
		va_start(argptr,fmt);
		cnt = vsprintf(str,fmt,argptr);
		va_end(argptr);
		}
	TextOut( hDC, x, y, (LPSTR)str, cnt );
	return cnt;
	}

/* Global Bresenham algorithm */

 /* private function */
int  inRect( int x, int y, struct BresenData * bd )
	{
	return bd->minx <= x && x <= bd->maxx  && bd->miny <= y && y <= bd->maxy;
	}

 /* public functions */
int  DDA_line( float ct, float st, float sx, float sy, float l, float t, float * x, float * y )
	{
	(*x) = sx + t * ct;
	(*y) = sy + t * st;
	return t <= l;
	}

void InitBresen( float dx, float dy, int sx, int sy, int ex, int ey, struct BresenData * bd )
	{
	float adx, ady;

	bd->vh = bd->incx = bd->incy = 0;
	bd->dx = dx;                    bd->dy = dy;
	bd->minx = min( sx, ex );       bd->maxx = max( sx, ex );
	bd->miny = min( sy, ey );       bd->maxy = max( sy, ey );
	adx = fabs( dx );               ady = fabs( dy );

	if( sy == ey )
		{
		bd->vh = 1;
		if( ex >= sx )          bd->incx = 1;
		else if( ex < sx )      bd->incx = -1;
		return;
		}
	else if( sx == ex )
		{
		bd->vh = 2;
		if( ey >= sy )          bd->incy = 1;
		else if( ey < sy )      bd->incy = -1;
		return;
		}

	if( adx > ady )
		{
		bd->e    = 2.0 * ady - adx;
		bd->inc1 = 2.0 * ady;
		bd->inc2 = 2.0 * ( ady - adx );
		}
	else
		{
		bd->e    = 2.0 * adx - ady;
		bd->inc1 = 2.0 * adx;
		bd->inc2 = 2.0 * ( adx - ady );
		}
	bd->incx = (dx > 0.0)? 1 : -1;
	bd->incy = (dy > 0.0)? 1 : -1;
	}

int Bresenham( int * x, int * y, struct BresenData * bd )
	{
	float adx, ady;

	if( bd->vh == 1 )
		{
		(*x) += bd->incx;
		return inRect( *x, *y, bd );
		}
	else if( bd->vh == 2 )
		{
		(*y) += bd->incy;
		return inRect( *x, *y, bd );
		}

	adx = fabs( bd->dx );           ady = fabs( bd->dy );

	if( adx > ady )
		{
		if( bd->e <= 0.0 )
			{
			bd->e += bd->inc1;
			}
		else
			{
			(*y)  += bd->incy;
			bd->e += bd->inc2;
			}
		(*x)  += bd->incx;
		}
	else
		{
		if( bd->e <= 0.0 )
			{
			bd->e += bd->inc1;
			}
		else
			{
			(*x)  += bd->incx;
			bd->e += bd->inc2;
			}

		(*y)  += bd->incy;
		}

	return inRect( *x, *y, bd );
	}

/* End of file */
