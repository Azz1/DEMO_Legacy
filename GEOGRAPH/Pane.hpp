// Pane.hpp
#if !defined(_PANE_HPP)
#define _PANE_HPP   1

#include <afxwin.h>
#include <afxext.h>
#include <afxtempl.h>
#include "..\srcpool\points.hpp"
#include "..\srcpool\3d.h"
#include "..\srcpool\Matrix.hpp"

class Pane : public fMatrix
	{
	public:
		float stepx, stepy, sx, sy, ex, ey;

		// Contour member variables
		int 	levelno;
		float minz, maxz;

		Pane()
			{
			stepx = stepy = sx = sy = ex = ey = maxz = minz = 0.0;
			levelno = 0;
			scrX = scrY = scrZ = NULL;
			}

		~Pane(){ clearscr(); }

		int  ReadData(CString &fname);
		int  DrawPane( CDC * dc, LPRECT rect, int op, COLORREF color );
		int  DrawCont3D( CDC * dc, LPRECT rect, int op, int hlev, COLORREF color );
		int  DrawCont2D( CDC * dc, LPRECT rect, int op, float csx, float csy, float cex, float cey );
		int  DrawMap( CDC * dc, LPRECT rect, int lev, int op, float csx, float csy, float cex, float cey );

		int  ContMark( CDC * dc, int lev, int op );

		int  Draw3D( CDC * dc, LPRECT rect, int op, int hlev );
		int  Draw2D( CDC * dc, LPRECT rect, int op, int lev, int color, float &csx, float &csy, float &cex, float &cey );
		void InitMapExt( LPRECT rect, float &csx, float &csy, float &cex, float &cey );

		void Contour( int lev );
		int  visible( int ix, int iy );
		int  visible( vector v );
		int  transscr();
		void clearscr();

	private:
		CArray<fLevel,fLevel>  levels;
		mMatrix<int> * scrX, * scrY, *scrZ;

		// Contour members
		void GetExt();
		void GetI( float h, mMatrix<short> & I );
		void GetP( float h, int ix, int iy, int v, float & x, float & y );
		int  ExtP( float h, int & ix, int & iy, int & v, float & x, float & y, mMatrix<short> & I );
		void GetCurve( float h, int idrec, int ix, int iy, int v, fLevel & level, mMatrix<short> & I );
		void Contourh( float h, fLevel & level );
		int  ContColour( int op, float h, int &r, int &g, int &b );
		void AdjustExt( LPRECT rect, float &csx, float &csy, float &cex, float &cey );

		// Shade members
		int  getposi(int wh, int i, float ix, float iy, float tanv, vector feq, int & pos);
		void faceeq( float ix, float iy, float iz, float tx, float ty, float tz, vector feq );
		int  pvisible( int wh, float ix, float iy, vector v );
		void Divedge( CDC * dc, LPRECT rect, int vi, int vj, int si, int sj );
		void Divedge( CDC * dc, LPRECT rect, vector v, vector s );
	};

#endif


