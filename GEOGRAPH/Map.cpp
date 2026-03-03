// Map.cpp

#include "Pane.hpp"
#include <stdlib.h>
#include "..\srcpool\common.h"

void Pane::InitMapExt( LPRECT rect, float &csx, float &csy, float &cex, float &cey )
	{
	csx = sx; csy = sy; cex = ex+stepx; cey = ey+stepy;
	AdjustExt( rect, csx, csy, cex, cey );
	}

void Pane::AdjustExt( LPRECT rect, float &csx, float &csy, float &cex, float &cey )
	{
	float rate = ( rect->bottom - rect->top )/( cey - csy );
	float L    = rect->right - rect->left;
	float dx   = ( cex - csx - L/rate )/2.0;
	csx += dx; cex -= dx;
	}

int  Pane::Draw2D( CDC* dc, LPRECT rect, int op, int lev, int color, float &csx, float &csy, float &cex, float &cey )
	{
	if( m == 0 || n == 0 )
		{
		Gprintf( dc->m_hDC, 0, 0, "No data read in." );
		return 0;
		}

	AdjustExt( rect, csx, csy, cex, cey );
	switch( op )
		{
		case 0:
			return DrawMap( dc, rect, lev, color, csx, csy, cex, cey );
		case 1:
			return DrawCont2D( dc, rect, color, csx, csy, cex, cey );
		default:
			Gprintf( dc->m_hDC, 0, 0, "Undefined option." );
			return 0;
		}
	}

int  Pane::DrawCont2D( CDC* dc, LPRECT rect, int op, float csx, float csy, float cex, float cey )
	{
	CPen  * savePen;
	float	z, dh;
	float	rate = ( rect->bottom - rect->top )/( cey - csy );

	int nl = levels.GetSize();
	if( nl == 0 )
		{
		Gprintf( dc->m_hDC, 0, 0, "Contour not initialized yet." );
		return 0;
		}

	z  = minz;
	dh = (maxz - minz)/levelno;

	for( int l = 0; l < nl; l ++ )
		{
		fLevel flev = levels[l];
		int nc = flev.GetSize();
		int r, g, b;

		ContColour( op, z, r, g, b );
		CPen Pen(PS_SOLID, 1, RGB(r, g, b));
		savePen = dc->SelectObject(&Pen);
		dc->SetROP2( R2_COPYPEN );
		for( int c = 0; c < nc; c ++ )
			{
			if( GetInputState() )
				{
				dc->SelectObject(savePen);
				return 0;
				}

			fCurve  fcur = flev[c];
			int np = fcur.GetSize();
			int p = 0;
			fPoint fpo = fcur[p++];

			dc->MoveTo( rect->left + (fpo[0]-csx)*rate, rect->bottom - (fpo[1]-csy)*rate );

			while( p < np )
				{
				fpo = fcur[p++];
				dc->LineTo( rect->left + (fpo[0]-csx)*rate, rect->bottom - (fpo[1]-csy)*rate );
				}
			}
		dc->SelectObject(savePen);
		z += dh;
		}

	ContMark( dc, levelno, op );
	return 1;
	}

int  Pane::DrawMap( CDC* dc, LPRECT rect, int lev, int op, float csx, float csy, float cex, float cey )
	{
	float rate = ( rect->bottom - rect->top )/( cey - csy );
	float dh   = (maxz - minz)/((lev==0)? 5:lev);

	for( float y = csy; y <= cey+stepy; y += stepy )
		for( float x = csx; x <= cex+stepx; x += stepx )
			{
			if( GetInputState() )
				return 0;

			int i = floor((x - sx)/stepx);
			int j = floor((y - sy)/stepy);
			if( i >=0 && i < n && j >= 0 && j < m )
				{
				int r, g, b;

				float h = (*this)[j][i];
				h = ((int)(h/dh))*dh;
				ContColour( op, h, r, g, b );

				CBrush * saveBrush;
				RECT     rct;

				rct.left   = rect->left+(x-csx)*rate;
				rct.bottom = rect->bottom-(y-csy)*rate;
				rct.right  = rect->left+(x-csx+stepx)*rate;
				rct.top    = rect->bottom-(y-csy+stepy)*rate;
				if( rct.left == rct.right && rct.top == rct.bottom )
					dc->SetPixel( rct.left, rct.bottom, RGB(r, g, b) );
				else
					{
					CBrush   brush(RGB(r,g,b));
					rct.right --;	rct.bottom --;
					saveBrush = dc->SelectObject( &brush );
					dc->FillRect( &rct, &brush );
					dc->SelectObject(saveBrush);
					}
				}
			}

	ContMark( dc, lev, op );
	return 1;
	}

int  Pane::ContMark( CDC* dc, int lev, int op )
	{
	int 	sz = 10, i = 0, r, g, b, sy = 0;
	float h  = maxz;
	float dh = (maxz - minz)/((lev==0)? 5:lev);
	CFont   Font;
	CFont * OldFont;

	Font.CreateFont( sz, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET,
					 OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
					 DEFAULT_QUALITY,    DEFAULT_PITCH||FF_DONTCARE,
					 NULL );
	OldFont = dc->SelectObject( &Font );
	while( h >= minz )
		{
		ContColour( op, h, r, g, b );
		dc->SetBkColor( RGB(r, g, b) );
		dc->TextOut( 0, sy, (LPSTR)"      ", 6 );

		if( i % 5 == 0 )
			Gprintf( dc->m_hDC, 12, sy, "%.2f", h );

		h  -= dh;
		sy += sz;
		i  ++;
		}
	Gprintf( dc->m_hDC, 12, sy-sz, "%.2f", minz );

	dc->SelectObject( OldFont );
	return 1;
	}

int  Pane::ContColour( int op, float h, int &r, int &g, int &b )
	{
	int   ret = 1;
	float m = max( fabs(maxz), fabs(minz) );

	if( m < FPS ) m = 1.0;
	if( op )
		r = g = b = 127.0*( h + m )/m;
	else
		{
		if( h < -FPS ) 	 { r = 0; b = 255.0*( h + m )/m; g = b/2; }
		else if( h > FPS ) { r = 255.0*h/m; g = 127; b = 0; }
		else 					 { r = 0; g = b = 127; }
		}

	if( r > 255 ) { r = 255; ret = 0; }
	if( g > 255 ) { g = 255; ret = 0; }
	if( b > 255 ) { b = 255; ret = 0; }

	return ret;
	}

// End of file
