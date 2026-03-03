// Contour.cpp

#include "Pane.hpp"
#include "..\srcpool\common.h"

int  Pane::DrawCont3D( CDC *dc, LPRECT rect, int op, int hlev, COLORREF color )
	{
	CPen * savePen;
	int    vb, i;
	float  z, dh;

	int nl = levels.GetSize();
	if( nl == 0 )
		{
		Gprintf( dc->m_hDC, 0, 0, "Contour not initialized yet." );
		return 0;
		}

	dh = (maxz - minz)/levelno;
	z  = minz+dh;
	i  = 1;

	for( int l = 0; l < nl; l ++ )
		{
		CPen  Pen(PS_SOLID, 1, ((i!=hlev)?color:RGB(255, 255, 0)));
		savePen = dc->SelectObject(&Pen);
		dc->SetROP2( R2_COPYPEN );

		fLevel flev = levels[l];
		int nc = flev.GetSize();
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
			vector v, buf;
			fPoint fpo = fcur[p++];

			v[0] = fpo[0]; v[1] = fpo[1]; v[2] = z;
			vb = trans( v, buf );
			if( op && vb ) vb = visible( (double*)v );
			if( vb )
				dc->MoveTo( rect->left + buf[0], rect->bottom - buf[1] );

			while( p < np )
				{
				int vb1;
				vector v1;
				fpo = fcur[p++];
				v1[0] = fpo[0]; v1[1] = fpo[1]; v1[2] = z;
				vb1 = trans( v1, buf );
				if( op && vb1 ) vb1 = visible( (double*)v1 );
				if( vb && vb1 )
					dc->LineTo( rect->left + buf[0], rect->bottom - buf[1] );
				else if( vb1 != vb )
					{
					if( vb )
						Divedge( dc, rect, (double*)v, (double*)v1 );
					else
						Divedge( dc, rect, (double*)v1, (double*)v );
					dc->MoveTo( rect->left + buf[0], rect->bottom - buf[1] );
					}
				else
					dc->MoveTo( rect->left + buf[0], rect->bottom - buf[1] );
				vb = vb1;
				v[0] = v1[0]; v[1] = v1[1];
				}
			}
		z += dh;   i ++;
		dc->SelectObject(savePen);
		}
	return 1;
	}

int  Pane::Draw3D( CDC *dc, LPRECT rect, int op, int hlev )
	{
	switch( op )
		{
		case 0:
			return DrawPane( dc, rect, 0, RGB(255, 255, 0) );
		case 1:
			return DrawPane( dc, rect, 1, RGB(255, 255, 0) );
		case 2:
			return DrawCont3D( dc, rect, 0, hlev, RGB(255, 0, 255) );
		case 3:
			return DrawCont3D( dc, rect, 1, hlev, RGB(255, 0, 255) );
		case 4:
			DrawPane( dc, rect, 1, RGB(255, 0, 255) );
			return DrawCont3D( dc, rect, 1, hlev, RGB(255, 255, 255) );
		default:
			Gprintf( dc->m_hDC, 0, 0, "Undefined option." );
			return 0;
		}
	}

void Pane::Contour( int lev )
	{
	float h, dh;

	if( levels.GetSize() != 0 )
		levels.RemoveAll();
	if( lev < 1 || m <= 0 || n <= 0 )
		return;

	levelno = lev;
	h  = minz;
	dh = (maxz - minz)/lev;
	if( dh < FPS ) dh = FPS;
	while( h <= maxz )
		{
		fLevel level;
		Contourh( h, level );
		h += dh;
		if( level.GetSize() != 0 )
			levels.Add( level );
		}
	}

void Pane::GetExt()
	{
	minz = maxz = (*this)[0][0];

	for( int i=0; i<m; i++ )
		for( int j=0; j<n; j++ )
			{
			if( (*this)[i][j] > maxz )
				maxz = (*this)[i][j];
			else if( (*this)[i][j] < minz )
				minz = (*this)[i][j];
			}
	if( maxz - minz < 1.0 ) { maxz = minz + 1.0; }
	}

void Pane::GetI( float h, mMatrix<short> & I )
	{
	int ix, iy;

	I[m-1][n-1] = 0;

	for( iy = 0; iy < m; iy ++ )
		{
		for( ix = 0; ix < n-1; ix ++ )
			if( ( ((*this)[iy][ix] < h) && ((*this)[iy][ix+1] >= h) )
					|| ( ((*this)[iy][ix] >= h) && ((*this)[iy][ix+1] < h) ) )
				I[iy][ix] = 1;
			else
				I[iy][ix] = 0;

		I[iy][n-1] = 0;
		}

	for( iy = 0; iy < m-1; iy ++ )
		for( ix = 0; ix < n; ix ++ )
			if( ( ((*this)[iy][ix] < h) && ((*this)[iy+1][ix] >= h) )
					|| ( ((*this)[iy][ix] >= h) && ((*this)[iy+1][ix] < h) ) )
				I[iy][ix] += 2;
	}

void Pane::GetP( float h, int ix, int iy, int v, float & x, float & y )
	{
	if( v == 1 )
		{
		x = sx + (ix + (h-(*this)[iy][ix])/((*this)[iy][ix+1]-(*this)[iy][ix]))*stepx;
		y = sy + iy*stepy;
		}
	else if( v == 2 )
		{
		x = sx + ix*stepx;
		y = sy + (iy + (h-(*this)[iy][ix])/((*this)[iy+1][ix]-(*this)[iy][ix]))*stepy;
		}
	}

int Pane::ExtP( float h, int & ix, int & iy, int & v, float & x, float & y, mMatrix<short> & I )
	{
	int v0 = v;

	if( v == 1 )
		{
		if( iy < m-1 )
			{
			v = I[iy][ix];
			if( v == 2 )
				goto GP;   				// 1.
			v = I[iy][ix+1];
			if( v >= 2 )
				{
				v = 2;	ix ++;
				goto GP;					// 2.
				}
			}
		if( iy > 0 )
			{
			v = I[iy-1][ix+1];
			if( v >= 2 )
				{
				v = 2; ix ++; iy --;
				goto GP;					// 3.
				}
			v = I[iy-1][ix];
			if( v == 2 || v == 1 )
				{
				iy --;
				goto GP;					// 4. , 5.
				}
			if( iy < m-1 )
				{
				v = I[iy+1][ix];
				if( v == 1 || v == 3 )
					{
					v = 1; iy ++;
					goto GP;				// 6.
					}
				}
			}
		}
	else if( v == 2 )
		{
		if( ix < n-1 )
			{
			v = I[iy][ix];
			if( v == 1 )
				goto GP;   				// 1.
			v = I[iy+1][ix];
			if( v == 1 || v == 3 )
				{
				v = 1;	iy ++;
				goto GP;					// 2.
				}
			}
		if( ix > 0 )
			{
			v = I[iy+1][ix-1];
			if( v == 1 || v == 3 )
				{
				v = 1; iy ++; ix --;
				goto GP;					// 3.
				}
			v = I[iy][ix-1];
			if( v == 2 || v == 1 )
				{
				ix --;
				goto GP;					// 4. , 5.
				}
			if( ix < n-1 )
				{
				v = I[iy][ix+1];
				if( v >= 2 )
					{
					v = 2; ix ++;
					goto GP;				// 6.
					}
				}
			}
		}
	v = v0;
	return 0;
 GP:
	I[iy][ix] -= v;
	GetP( h, ix, iy, v, x, y );
	return 1;
	}

void Pane::GetCurve( float h, int idrec, int ix, int iy, int v, fLevel & level, mMatrix<short> & I )
	{
	float   x, y;
	int 	  in, v0, ix0, iy0;
	fCurve  c;

	if( idrec == 5 )
		{
		v0 = v; ix0 = ix; iy0 = iy;
		}

	I[iy][ix] -= v;
	GetP( h, ix, iy, v, x, y );
	fPoint p(x, y);

	c.Add( p );
	do
		{
		in = ExtP( h, ix, iy, v, x, y, I );
		if( in )
			{
			fPoint pe(x, y);
			c.Add( pe );
			}
		}while( in );
	if( idrec == 5 )
		{
		I[iy0][ix0] += v0;
		in = ExtP( h, ix, iy, v, x, y, I );
		if( in )
			{
			fPoint pe(x, y);
			c.Add( pe );
			}
		}
	level.Add( c );
	}

void Pane::Contourh( float h, fLevel & level )
	{
	int ix, iy, idrec, v;
	mMatrix<short>  I(m,n);

	GetI( h, I );

	idrec = 1;
	for( ix = 0, iy = 0; ix < n; ix ++ )
		{
		v = I[iy][ix];
		if( v == 3 ) v -= 2;
		if( v == 1 )
			GetCurve( h, idrec, ix, iy, v, level, I );
		}
	idrec = 2;
	for( ix = n-1, iy = 0; iy < m; iy ++ )
		{
		v = I[iy][ix];
		if( v == 2 )
			GetCurve( h, idrec, ix, iy, v, level, I );
		}
	idrec = 3;
	for( ix = 0, iy = m-1; ix < n; ix ++ )
		{
		v = I[iy][ix];
		if( v == 1 )
			GetCurve( h, idrec, ix, iy, v, level, I );
		}
	idrec = 4;
	for( ix = 0, iy = 0; iy < m; iy ++ )
		{
		v = I[iy][ix];
		if( v == 3 ) v --;
		if( v == 2 )
			GetCurve( h, idrec, ix, iy, v, level, I );
		}
	idrec = 5;
	for( iy = 0; iy < m; iy ++ )
		for( ix = 0; ix < n; ix ++ )
			{
			v = I[iy][ix];
			if( v == 3 ) v --;
			if( v == 2 )
				GetCurve( h, idrec, ix, iy, v, level, I );
			}
	}

// End of file
