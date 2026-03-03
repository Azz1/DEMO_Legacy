// Diagram.hpp
#if !defined(_DIAGRAM_HPP)
#define _DIAGRAM_HPP   1

#include <afxwin.h>
#include <afxext.h>
#include <afxtempl.h>
#include "..\srcpool\points.hpp"
#include "..\srcpool\matrix.hpp"

class Diagram : public fLevel
	{
	public:

		Diagram()
			{
			nc = np = 0;
			}

		int  Dline( CDC *dc, LPRECT rect, int s, COLORREF color );
		int  Scurve( CDC *dc, LPRECT rect, int s, COLORREF color );
		int  Fcurve( CDC *dc, LPRECT rect, int s, float d, COLORREF color );

		int  ReadData( CString fname, float FAR * minx, float FAR * miny, float FAR * maxx, float FAR * maxy, float FAR * stepx, float FAR * stepy );
		void Mark( CDC *dc, LPRECT rect, float ratex, float ratey, float timex, float timey, int draw );
		int  diagram( CDC *dc, LPRECT rect, int grid, int curve, int p_off, float frac, float stepx, float stepy, float csx, float csy, float cex, float cey );

	private:
		int    nc, np;
		char   title[40];
		fLevel l;

		void transp( float ratex, float ratey, float csx, float csy );
		void Get_dp( fCurve & p, mMatrix<float> & dp, mVector<float> & L, int n );

	};


#endif
