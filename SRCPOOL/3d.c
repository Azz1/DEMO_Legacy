/*
 * 3d.c
 */

#include "..\srcpool\3d.h"

static double  v,  u;
static double  a,  b,  c,  d,  e,  f;

static int		valid;
static int     Vsx,Vsy;
static double  D;

void GetEyePosi( vector eye )
	{
	eye[0] = a+d;	eye[1] = b+e;	eye[2] = c+f;
	}

int Init( LPRECT rect, float ox, float oy, float oz, float Radiu, float Theta, float Rz, float dep )
	{
	float  tmp;

	Theta /= 360.0;
	Theta -= floor( Theta );
	Theta *= 360.0;

	tmp    = fabs(Theta)/180.0;

	if( tmp - floor(tmp) < 0.01 )
		{
		if( Theta > 0.0 || Theta > 180.0 )
			Theta += 0.01;
		else
			Theta -= 0.01;
		}

	if( Theta > 180.0 )
		{
		Theta = 360.0 - Theta;
		Rz   += 180.0;
		}

	d  = ox; e  = oy; f = oz;
	a  = Radiu * cos( PI*Rz/180.0 ) * sin( PI*Theta/180.0 );
	b  = Radiu * sin( PI*Rz/180.0 ) * sin( PI*Theta/180.0 );
	c  = Radiu * cos( PI*Theta/180.0 );

	v  = sqrt( a*a + b*b );
	u  = sqrt( a*a + b*b + c*c );

	D = fabs(dep);                  /* eye to observe plane */

	Vsx   = ( rect->right - rect->left + 1 ) / 2;
	Vsy   = ( rect->bottom - rect->top + 1 ) / 2;
	valid = (u > 100.0*FPS && v > 100.0*FPS && D > 100.0*FPS);

	return valid;
	}

/*
													| -b/v    -ac/uv  -a/u  0 |
	[xe ye ze 1] = [xw-d yw-e zw-f 1] * |  a/v    -bc/uv  -b/u  0 |
													|  0       v/u    -c/u  0 |
													|  0       0       u    1 |

													| -b/v     a/v     0    0 |
	[xw-d yw-e zw-f 1] = [xe ye ze 1] * | -ac/uv  -bc/uv   v/u  0 |
													| -a/u    -b/u    -c/u  0 |
													|  a       b       c    1 |
 */

int transEye(vector posi, vector eye)
	{
	double  xw, yw, zw, ab;

	if( valid )
		{
		xw = posi[0]-d; yw = posi[1]-e; zw = posi[2]-f;
		ab = a*xw + b*yw;

		eye[0] = ( -b*xw + a*yw )/v;
		eye[1] = ( -ab*c + zw*v*v )/(u*v);
		eye[2] = ( -ab   - c*zw + u*u )/u;
		}
	return valid;
	}

int EyeToScreenXYZ(vector eye, double *x, double *y, double *z)          /* xe ye ze -> xs ys zs */
	{
	double  w, xs, ys, zs;

	if( valid && (eye[2] >= FPS) )
		{
		w    = eye[2] / D;
		xs   = eye[0] / w;
		ys   = eye[1] / w;
		zs   = eye[2];
		(*x) = xs + Vsx;
		(*y) = ys + Vsy;
		if( fabs( xs ) <= 2048.0 && fabs(ys) <= 2048.0 )
			{
			(*z) = zs;
			return 1;
			}
		}
	else
		{
		if(eye[0] > FPS) 		  (*x) = 9999.9 + Vsx;
		else if(eye[0] < -FPS) (*x) = -9999.9 + Vsx;
		else 						  (*x) = Vsx;
		if(eye[1] > FPS) 		  (*y) = 9999.9 + Vsy;
		else if(eye[1] < -FPS) (*y) = -9999.9 + Vsy;
		else 						  (*y) = Vsy;
		}
	(*z) = -1.0;
	return 0;
	}

int EyeToScreen(vector eye, vector result)          /* xe ye ze -> xs ys zs */
	{
	return EyeToScreenXYZ( eye, &result[0], &result[1], &result[2] );
	}

int transXYZ(vector posi, double * x, double * y, double * z)          /* xw yw zw -> xe ye ze -> xs ys zs */
	{
	vector  eye;

	if( transEye( posi, eye ) )
		return EyeToScreenXYZ(eye, x, y, z);
	return 0;
	}

int trans(vector posi, vector result)          /* xw yw zw -> xe ye ze -> xs ys zs */
	{
	return transXYZ( posi, &result[0], &result[1], &result[2] );
	}

/* Inverse functions */

int  transWldXYZ( vector eye, double * x, double * y, double * z )
	{
	double  xe, ye, ze, cv, ux, uv;

	if( valid )
		{
		xe = eye[0]; ye = eye[1]; ze = eye[2];
		ux = u*xe;	uv = u*v;  cv = c*ye + v*ze;

		(*x) = a + d - ( b*ux + a*cv )/uv;
		(*y) = b + e + ( a*ux - b*cv )/uv;
		(*z) = c + f + ( v*ye - c*ze )/u;
		}
	return valid;
	}

int  ScreenToEye(vector scr, vector result)
	{
	double  w;

	if( valid && (scr[2] >= FPS) )
		{
		w  = scr[2] / D;
		result[0] = (scr[0] - Vsx)*w;
		result[1] = (scr[1] - Vsy)*w;
		result[2] = scr[2];
		return 1;
		}
	return 0;
	}

int  transInvXYZ(vector scr, double * x, double * y, double * z)
	{
	vector  eye;

	if( ScreenToEye(scr, eye) )
		return transWldXYZ( eye, x, y, z );
	return 0;
	}

int  transInv( vector scr, vector result )
	{
	return transInvXYZ( scr, &result[0], &result[1], &result[2] );
	}


/* End of file */
