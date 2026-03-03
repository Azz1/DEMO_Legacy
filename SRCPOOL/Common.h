#if !defined(_COMMON_H)
#define	_COMMON_H		1

#ifdef __cplusplus
    #define EXTERN_C    extern "C"
#else
    #define EXTERN_C    extern
#endif

#include <windows.h>
#include <time.h>

#define CYCLE	(CLOCKS_PER_SEC)

struct BresenData
	{
	int 	vh;
	int 	incx, incy;
	int	minx, miny, maxx, maxy;
	float   e, dx, dy, inc1, inc2;
	};

EXTERN_C int  DDA_line( float ct, float st, float sx, float sy, float l, float t, float * x, float * y );
EXTERN_C void InitBresen( float dx, float dy, int sx, int sy, int ex, int ey, struct BresenData * bd );
EXTERN_C int  Bresenham( int * x, int * y, struct BresenData * bd );
EXTERN_C int  Gprintf(HDC hDC, int x, int y, char far * fmt, ...);

#endif

/* End of file */

