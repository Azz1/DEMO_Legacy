/* 3d.h */
#if !defined(_3D_H)
#define _3D_H   1

#ifdef __cplusplus
    #define EXTERN_C    extern "C"
#else
    #define EXTERN_C    extern
#endif

#include <windows.h>
#include "..\srcpool\mat.h"

EXTERN_C void GetEyePosi( vector eye );
EXTERN_C int  Init( LPRECT rect, float ox, float oy, float oz,  float Radiu, float Theta, float Rz, float dep );

EXTERN_C int  transEye( vector posi, vector eye );
EXTERN_C int  EyeToScreenXYZ(vector eye, double *x, double *y, double *z);
EXTERN_C int  EyeToScreen(vector eye, vector result);
EXTERN_C int  transXYZ(vector posi, double * x, double * y, double * z);
EXTERN_C int  trans( vector posi, vector result );

EXTERN_C int  transWldXYZ(vector eye, double * x, double * y, double * z );
EXTERN_C int  ScreenToEye(vector scr, vector result);
EXTERN_C int  transInvXYZ(vector scr, double * x, double * y, double * z);
EXTERN_C int  transInv( vector scr, vector result );

#endif

/* End of file */
