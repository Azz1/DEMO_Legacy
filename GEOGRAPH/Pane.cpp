// Pane.cpp

#include "Pane.hpp"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "..\srcpool\common.h"

int Pane::ReadData( CString & fname )
	{
	FILE * fp;
	char buf[20];

	if( (fp=fopen( fname, "r" )) == NULL )
		{
		AfxMessageBox( "Error open file !", MB_OK );
		return 0;
		}

	fscanf( fp, "%s", buf );
	fname = buf;

	fscanf( fp, "%d %d %f %f", &n, &m, &stepx, &stepy );
	sx = - ( n - 1 ) * stepx / 2.0;
	sy = - ( m - 1 ) * stepy / 2.0;
	ex =   ( n - 1 ) * stepx / 2.0;
	ey =   ( m - 1 ) * stepy / 2.0;

	Reset(m, n, fp);

	fclose( fp );
	GetExt();
	return 1;
	}

void Pane::faceeq( float ix, float iy, float iz, float tx, float ty, float tz, vector feq )
	{
	float mx, my, mz, mz2;
	mx = tx - ix; 	    my = ty - iy; 	  mz = tz - iz;  mz2 = mz*mz;
	feq[0] = -mz2*mx;  feq[1] = -mz2*my;  feq[2] = (mx*mx+my*my)*mz;
	feq[3] = - (feq[0]*ix + feq[1]*iy + feq[2]*iz);
	}

int  Pane::getposi(int wh, int i, float ix, float iy, float tanv, vector feq, int & pos)
	{
	int     fr;
	float   v, rate, zs;

	if( ! wh )
		{
		v = iy + tanv*( i - ix );   fr = floor( v );
		if( fr < 0 || fr >= m-1 ) return 0;
		rate = v - fr;
		zs = (*this)[fr][i] + rate*( (*this)[fr+1][i] - (*this)[fr][i] );
		}
	else
		{
		v = ix + tanv*( i - iy );   fr = floor( v );
		if( fr < 0 || fr >= n-1 ) return 0;
		rate = v - fr;
		zs = (*this)[i][fr] + rate*( (*this)[i][fr+1] - (*this)[i][fr] );
		}

	double p;
	if( ! wh )
		pos = relpfXYZ( i, v, zs, feq, &p );
	else
		pos = relpfXYZ( v, i, zs, feq, &p );

	return 1;
	}

int Pane::pvisible( int wh, float ix, float iy, vector v )
	{
	float  tox, toy, tanx, tany;
	int	 upx, upy, bx, by, dx, dy;
	vector eye, feq;

	if( wh )
		{
		if( (*scrZ)[iy][ix] < 0 ) return 0;
		}
	else if( !trans( v, feq ) ) return 0;

	GetEyePosi( eye );
	tox = (eye[0]-sx)/stepx;
	toy = (eye[1]-sy)/stepy;

	if( fabs( tox - ix ) <= 1.0 )	upx = 0;
	else
		{
		if( tox > ix )
			{
			upx = 1;  bx = ceil(ix);
			if( fabs(ix-bx) <= FPS ) bx ++;
			dx = floor(tox);
			if( dx > n-1 ) dx = n-1;
			if( bx > dx )  upx = 0;
			}
		else
			{
			upx = -1; bx = floor(ix);
			if( fabs(ix-bx) <= FPS ) bx --;
			dx = ceil(tox);
			if( dx < 0 )  dx = 0;
			if( bx < dx ) upx = 0;
			}
		tany = ( toy - iy ) / ( tox - ix );
		}

	if( fabs( toy - iy ) <= 1.0 )	upy = 0;
	else
		{
		if( toy > iy )
			{
			upy = 1; by = ceil(iy);
			if( fabs(iy-by) <= FPS ) by ++;
			dy = floor(toy);
			if( dy > m-1 ) dy = m-1;
			if( by > dy )  upy = 0;
			}
		else
			{
			upy = -1; by = floor(iy);
			if( fabs(iy-by) <= FPS ) by --;
			dy = ceil(toy);
			if( dy < 0 )  dy = 0;
			if( by < dy ) upy = 0;
			}
		tanx = ( tox - ix ) / ( toy - iy );
		}

	int    up = -2, down = 2;
	int    pos = down;
	faceeq( ix, iy, v[2], tox, toy, eye[2], feq );
	if( upx != 0 )
		{
		for( int i = bx; i != dx+upx; i += upx )
			{
			if(!getposi( 0, i, ix, iy, tany, feq, pos )) break;
			if( pos > up )   up = pos;
			if( pos < down ) down = pos;
			if( down <= 0 && 0 <= up ) return 0;
			}
		}
	if( upy != 0 )
		{
		for( int i = by; i != dy+upy; i += upy )
			{
			if(!getposi( 1, i, ix, iy, tanx, feq, pos )) break;
			if( pos > up )   up = pos;
			if( pos < down ) down = pos;
			if( down <= 0 && 0 <= up ) return 0;
			}
		}
	int fx = floor(tox), fy = floor(toy);
	if( 0 <= fx && fx < n-1 && 0 <= fy && fy < m-1 )
		{
		double dd;
		dd = ((*this)[toy][tox]+(*this)[toy+1][tox]+(*this)[toy][tox+1]+(*this)[toy+1][tox+1])/4.0;
		pos = relpfXYZ( tox, toy, dd, feq, &dd );
		if( pos > up )   up = pos;
		if( pos < down ) down = pos;
		if( down <= 0 && 0 <= up ) return 0;
		}

	return 1;
	}

int Pane::visible( vector v )
	{
	return pvisible( 0, (v[0]-sx)/stepx, (v[1]-sy)/stepy, v );
	}

int Pane::visible( int ix, int iy )
	{
	vector v;
	if( (*scrZ)[iy][ix] < 0 ) return 0;
	v[0] = sx + ix*stepx;
	v[1] = sy + iy*stepy;
	v[2] = (*this)[iy][ix];
	return pvisible( 1, ix, iy, v );
	}

void Pane::Divedge( CDC* dc, LPRECT rect, int vi, int vj, int si, int sj )
	{
	double tol;
	vector vis, shd, mid, buf, buf0, d;

	tol = FPS*10000.0;
	vis[0]  = sx + vi*stepx;  	vis[1]  = sy + vj*stepy;
	vis[2]  = (*this)[vj][vi];
	shd[0]  = sx + si*stepx;  	shd[1]  = sy + sj*stepy;
	shd[2]  = (*this)[sj][si];
	buf0[0] = (*scrX)[vj][vi];	buf0[1] = (*scrY)[vj][vi];
	buf0[2] = (*scrZ)[vj][vi];

	dc->MoveTo( rect->left + buf0[0], rect->bottom - buf0[1] );

	do
		{
		vecplus( mid, vis, shd );
		vecdivv( mid, mid, 2.0 );

		if( visible( (double*)mid ) )
			{
			trans( mid, buf );
			dc->LineTo( rect->left + buf[0], rect->bottom - buf[1] );
			vecminus( d, buf, buf0 );
			if( fabs(d[0]) <= 1 && fabs(d[1]) <= 1 )
				break;
			veccopy( buf0, buf );
			veccopy( vis, mid );
			}
		else
			{
			veccopy( shd, mid );
			}
		vecminus( mid, vis, shd );
		} while( ! vecnull( mid, tol ) );
	}

void Pane::Divedge( CDC* dc, LPRECT rect, vector v, vector s )
	{
	double tol;
	vector vis, shd, mid, buf, buf0, d;

	tol = FPS*10000.0;
	veccopy( vis, v );
	veccopy( shd, s );
	trans( vis, buf0 );

	dc->MoveTo( rect->left + buf0[0], rect->bottom - buf0[1] );

	do
		{
		vecplus( mid, vis, shd );
		vecdivv( mid, mid, 2.0 );

		if( visible( (double*)mid ) )
			{
			trans( mid, buf );
			dc->LineTo( rect->left + buf[0], rect->bottom - buf[1] );
			vecminus( d, buf, buf0 );
			if( fabs(d[0]) <= 1 && fabs(d[1]) <= 1 )
				break;
			veccopy( buf0, buf );
			veccopy( vis, mid );
			}
		else
			{
			veccopy( shd, mid );
			}
		vecminus( mid, vis, shd );
		} while( ! vecnull( mid, tol ) );
	}

int Pane::transscr()
	{
	double x, y, z;
	vector v;

	clearscr();
	scrX = new mMatrix<int>(m, n);
	scrY = new mMatrix<int>(m, n);
	scrZ = new mMatrix<int>(m, n);
	if( scrX == NULL || scrY == NULL || scrZ == NULL )
		{
		clearscr();
		return 0;
		}

	for( int j = 0; j < m; j ++ )
		{
		v[1] = sy + j*stepy;
		for( int i = 0; i < n; i ++ )
			{
			if( GetInputState() )
				{
				clearscr();
				return 0;
				}

			v[0] = sx + i*stepx;
			v[2] = (*this)[j][i];
			transXYZ( v, &x, &y, &z );
			(*scrX)[j][i] = x; (*scrY)[j][i] = y; (*scrZ)[j][i] = z;
			}
		}
	return 1;
	}

void Pane::clearscr()
	{
	if( scrX != NULL ) {	delete scrX; scrX = NULL; }
	if( scrY != NULL ) {	delete scrY; scrY = NULL; }
	if( scrZ != NULL ) {	delete scrZ; scrZ = NULL; }
	}

int Pane::DrawPane( CDC* dc, LPRECT rect, int op, COLORREF color )
	{
	CPen  * savePen;
	CPen	Pen(PS_SOLID, 1, color);
	int 	i, j;
	short   vb;

	if( m <=0 || n <= 0 )
		return 0;

	mVector<short>  vis(n);
	if( !transscr() ) return 0;

	savePen = dc->SelectObject(&Pen);
	dc->SetROP2( R2_COPYPEN );

	vis[0] = (op)? visible( 0, 0 ) : ((*scrZ)[0][0] >= 0 );
	dc->MoveTo( rect->left + (*scrX)[0][0], rect->bottom - (*scrY)[0][0] );

	for( i = 1; i < n; i ++ )
		{
		vis[i] = (op)? visible( i, 0 ) : ((*scrZ)[0][i] >= 0 );
		if( vis[i-1] && vis[i] )
			dc->LineTo( rect->left + (*scrX)[0][i], rect->bottom - (*scrY)[0][i] );
		else if( vis[i-1] != vis[i] )
			{
			if( vis[i-1] )
				Divedge( dc, rect, i-1, 0, i, 0 );
			else
				Divedge( dc, rect, i, 0, i-1, 0 );
			dc->MoveTo( rect->left + (*scrX)[0][i], rect->bottom - (*scrY)[0][i] );
			}
		else
			dc->MoveTo( rect->left + (*scrX)[0][i], rect->bottom - (*scrY)[0][i] );
		}

	for( j = 1; j < m; j ++ )
		{
		for( i = 0; i < n; i ++ )
			{
			if( GetInputState() )
				{
				dc->SelectObject(savePen);
				clearscr();
				return 0;
				}

			vb = (op)? visible( i, j ) : ((*scrZ)[j][i] >= 0 );
			dc->MoveTo( rect->left + (*scrX)[j-1][i], rect->bottom - (*scrY)[j-1][i] );
			if( vb && vis[i] )
				dc->LineTo( rect->left + (*scrX)[j][i], rect->bottom - (*scrY)[j][i] );
			else if( vb != vis[i] )
				{
				if( ! vb )
					Divedge( dc, rect, i, j-1, i, j );
				else
					Divedge( dc, rect, i, j, i, j-1 );
				}
			vis[i] = vb;
			}

		dc->MoveTo( rect->left + (*scrX)[j][0], rect->bottom - (*scrY)[j][0] );
		for( i = 1; i < n; i ++ )
			if( vis[i] && vis[i-1] )
				dc->LineTo( rect->left + (*scrX)[j][i], rect->bottom - (*scrY)[j][i] );
			else if( vis[i-1] != vis[i] )
				{
				if( vis[i-1] )
					Divedge( dc, rect, i-1, j, i, j );
				else
					Divedge( dc, rect, i, j, i-1, j );
				dc->MoveTo( rect->left + (*scrX)[j][i], rect->bottom - (*scrY)[j][i] );
				}
			else
				dc->MoveTo( rect->left + (*scrX)[j][i], rect->bottom - (*scrY)[j][i] );
		}
	dc->SelectObject(savePen);
	clearscr();
	return 1;
	}

// End od file


