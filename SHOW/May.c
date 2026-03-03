/*
 * May.c
 */

#include <windows.h>
#include <math.h>

static double quene[6];
static int    head, tail;

void   addquene( double v )
	{
	quene[ tail ] = v;
	tail = (tail+1) % 6;
	if( tail == head )
		head = (head+1) % 6;
	}

int   is_in( double v )
	{
	int i;
	for( i = head; i != tail; i = (i+1)%6 )
		if( fabs( quene[i] - v ) < 0.00001 )
			return 1;
	return 0;
	}

int May( HDC hDC, LPRECT rect, int times, double csx, double csy, double cex, double cey )
	{
	int     i, j;
	double  value, r, ratex, ratey;

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	for( i = 0; i < rect->right-rect->left+1; i ++)
		{
		if( GetInputState() )
			return 0;

		r = csx + i/ratex;
		value = 0.2;
		head = tail = 0;

		for( j = 0; j < times; j ++ )
			{
			value = r * value * ( 1.0 - value );

			if( value > 1.0 || value < 0.0 )
				break;
			}

		for( j = 0; j < rect->bottom - rect->top + 1; j ++ )
			{
			if( value > 1.0  || value < 0.0 )
				{
				i = rect->right - rect->left + 1;
				break;
				}

			if( value >= csy && value <= cey )
				SetPixel( hDC, rect->left + i, rect->bottom - (value-csy)*ratey, RGB( 255, 255, 255 ) );

			if( j < 8 )
				addquene( value );

			value = r * value * ( 1.0 - value );

			if( j < 8 )
				if( is_in( value ) )
					break;
			}
		}
	return 1;
	}



/* End of file */
