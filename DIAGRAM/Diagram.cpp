// Diagram.cpp

#include "diagram.hpp"
#include <stdio.h>
#include <string.h>

#define COLORS		8

static int ColorMap[COLORS][3] = {
				 { 255, 255, 0 },   { 255, 0, 0 },
				 { 0, 255, 0 },     { 255, 0, 255 },
				 { 0, 255, 255 },   { 155, 100, 200 },
				 { 0, 200, 130 },   { 255, 255, 255 }
			  };

int Diagram::ReadData( CString fname, float FAR * minx, float FAR * miny, float FAR * maxx, float FAR * maxy, float FAR * stepx, float FAR * stepy )
{
	FILE * fp;
	char buf[400];

	if( (fp=fopen( fname, "r" )) == NULL )
	{
		AfxMessageBox( "Error open file !", MB_OK );
		return 0;
	}

	fscanf( fp, "%s", title );
	fscanf( fp, "%d", &nc );
	np = 0;
	*minx = *miny = *maxx = *maxy = 0.0;
	if( GetSize() != 0 ) 
		RemoveAll();

	for( int i = 0; i < nc; i ++ )
	{
		int 	 np1;
		fCurve c;

		np1 = 0;
		while( ! feof( fp ) )
		{
			int	j;
			char 	value[50];
			fPoint 	p;

			if( fscanf( fp, "%f", &p[0] ) != 1 ) break;
			for( j = 0; j <= i; j ++ )
				fscanf( fp, "%s", value );
			fgets( buf, 399, fp );
                np1 ++;

            if( value[0] == '*' )
				continue;

            p[1] = atof( value );
			c.Add( p );
			if( p[0] > *maxx )  *maxx = p[0];
			else if( p[0] < *minx )  *minx = p[0];
			if( p[1] > *maxy )  *maxy = p[1];
			else if( p[1] < *miny )  *miny = p[1];
		}
		if( c.GetSize() != 0 )
			(*this).Add( c );

		if( np < np1 )
			np = np1;

		rewind( fp );
		fgets( buf, 399, fp );
	}

	*stepx = ( *maxx - *miny ) / 15.0;
	*stepy = ( *maxy - *miny ) / 15.0;

	nc = GetSize();
	fclose( fp );
	return 1;
}

void Diagram::transp( float ratex, float ratey, float csx, float csy )
	{
	if( l.GetSize() != 0 )
		l.RemoveAll();

	for( int i = 0; i < nc; i ++ )
		{
		fCurve c;
        int    np1 = (*this)[i].GetSize();
		for( int j = 0; j < np1; j ++ )
			{
			fPoint  p;
			p[0] = ((*this)[i][j][0] - csx)*ratex;
			p[1] = ((*this)[i][j][1] - csy)*ratey;
			c.Add( p );
			}
		l.Add( c );
		}
	}

void Diagram::Mark( CDC *dc, LPRECT rect, float ratex, float ratey, float timex, float timey, int draw )
	{
	CPen * savePen;
	CPen   Pen1(PS_SOLID, 2, RGB( 250, 250, 250 ));
	CPen   Pen2(PS_SOLID, 1, RGB(   0,   0, 255 ));
	float  stepx, stepy;
	float  x0 = rect->left;
	float  y0 = rect->bottom;

	stepx = ratex * timex;
	stepy = ratey * timey;

	stepx = (stepx < 1.0)? 1.0 : stepx;
	stepy = (stepy < 1.0)? 1.0 : stepy;

	savePen = dc->SelectObject(&Pen1);
	dc->SetROP2(R2_COPYPEN );
	dc->MoveTo( x0, y0 );
	dc->LineTo( rect->right, y0 );
	dc->MoveTo( x0, y0 );
	dc->LineTo( x0, rect->top );
	dc->SelectObject(savePen);

	savePen = dc->SelectObject(&Pen2);
	dc->SetROP2( R2_COPYPEN );
	while( x0 <= rect->right )
		{
		dc->MoveTo( x0, y0-2 );
		if( draw )
			dc->LineTo( x0,  rect->top );
		else
			dc->LineTo( x0,  y0 - 4 );
		x0 += stepx;
		}

	while( y0 >= rect->top )
		{
		dc->MoveTo( rect->left+2, y0 );
		if( draw )
			dc->LineTo( rect->right, y0 );
		else
			dc->LineTo( rect->left+4, y0 );
		y0 -= stepy;
		}
	dc->SelectObject(savePen);

	if( draw )
		{
		savePen = dc->SelectObject(&Pen1);
		dc->SetROP2( R2_COPYPEN );
		dc->MoveTo( rect->left,  rect->bottom );
		dc->LineTo( rect->right, rect->bottom );
		dc->MoveTo( rect->left,  rect->bottom );
		dc->LineTo( rect->left,  rect->top );
		dc->SelectObject(savePen);
		}
	}

int Diagram::diagram( CDC *dc, LPRECT rect, int grid, int curve, int p_off, float frac, float stepx, float stepy, float csx, float csy, float cex, float cey )
	{
	CPen * savePen;
	int    ret;
	double ratex, ratey;

	if( fabs(cex - csx) < FPS || fabs(cey - csy) < FPS )
		return 0;

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top + 1 ) / ( cey - csy );

	transp( ratex, ratey, csx, csy );
	Mark( dc, rect, ratex, ratey, stepx, stepy, grid );

	for( int i = 0; i < nc; i ++ )
		{
		int      s = i%COLORS;
		COLORREF color = RGB(ColorMap[s][0], ColorMap[s][1], ColorMap[s][2]);

		switch( curve )
			{
			case 0:
				ret = Dline( dc, rect, i, color );
				break;
			case 1:
				ret = Scurve( dc, rect, i, color );
				break;
			case 2:
				ret = Fcurve( dc, rect, i, frac, color );
				break;
			default:
				break;
			}
		}

	if( ! p_off )
		{
		CPen pen(PS_SOLID, 2, RGB( 255, 0, 255 ));

		savePen = dc->SelectObject( &pen );
		dc->SetROP2( R2_COPYPEN );

		for ( int i = 0; i < nc; i ++ )
			for( int j = 0; j < l[i].GetSize(); j ++ )
				dc->Ellipse( rect->left+l[i][j][0]-2, rect->bottom-l[i][j][1]-2,
							 rect->left+l[i][j][0]+2, rect->bottom-l[i][j][1]+2 );

		dc->SelectObject(savePen);
		}

	return ret;
	}

// End of file

