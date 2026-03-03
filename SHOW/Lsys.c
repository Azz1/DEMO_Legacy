/* Lsystem.c */

#include <windows.h>
#include <math.h>
#include <string.h>

#define PI	3.1415926535
#define MAXL    300

static char     mask[26];
static char     rule[26][20];
static void     (* proc[26])( HDC hDC, LPRECT rect, double csx, double csy );

static char     workspace[MAXL][2];
static int      top = 0;

static double delta = 0.0;
static double theta = 0.0;
static double x, y, LL;
static int    cn;
static double ratex, ratey;
static double factor;

/* user stack */
#define ST      40

static double XX[ST], YY[ST], AA[ST];
static int    st;

static void  A( HDC hDC, LPRECT rect, double csx, double csy );
static void  B( HDC hDC, LPRECT rect, double csx, double csy );
static void  C( HDC hDC, LPRECT rect, double csx, double csy );
static void  D( HDC hDC, LPRECT rect, double csx, double csy );
static void  E( HDC hDC, LPRECT rect, double csx, double csy );

static void  DoNothing( HDC hDC, LPRECT rect, double csx, double csy );

int push( char * str, int n )
	{
	int  l, i;

	l = strlen( str );

	if( top + l >= MAXL )
		return 0;

	for( i = 0; i < l; i ++ )
		{
		workspace[top][0] = str[ l - i - 1 ];
		workspace[top++][1] = (char)n;
		}
	return 1;
	}

int pop( char * c, int * n )
	{
	if( top <= 0 )
		return 0;

	top --;
	* c = workspace[top][0];
	* n = workspace[top][1];

	return 1;
	}

int func( HDC hDC, LPRECT rect, double csx, double csy, int level )
	{
	char c;
	int  n;

	while( pop( &c, &n ) )
		{
		if( GetInputState() )
			return 0;

		cn = n;

		if( n == level || mask[ c - 'A' ] == 0 )
			(* proc[ c - 'A' ])( hDC, rect, csx, csy );
		else if( mask[ c - 'A' ] )
			{
			if( push( rule[ c-'A' ], n + 1 ) == 0 )
				{
				MessageBox( GetFocus(), (LPSTR)"Stack overflow !", NULL, MB_OK );
				return 0;
				}
			}
		}
	return 1;
	}

int  L_system( HDC hDC, LPRECT rect, int level, double x0, double y0,
		double t0, double d0, double L0, double fac, double csx,
		double csy, double cex, double cey, char * s, char * use )
	{
	int        i;

	ratex = ( rect->right - rect->left + 1 ) / ( cex - csx );
	ratey = ( rect->bottom - rect->top  + 1 ) / ( cey - csy );

	for( i = 0; i < 26; i ++ )
		{
		mask[i]    = 0;
		rule[i][0] = '\0';
		proc[i]    = DoNothing;
		}

	for( i = 0; i < strlen( use ); i ++ )
		mask[ use[i] - 'A' ] = 1;

	strcpy( rule[ 'C' - 'A' ], "CACBBCAC" );
	strcpy( rule[ 'F' - 'A' ], "FI" );
	strcpy( rule[ 'G' - 'A' ], "BHDAGEI" );
	strcpy( rule[ 'H' - 'A' ], "AGDBHEI" );
	strcpy( rule[ 'I' - 'A' ], "DACCCEDBCCCEC" );
	strcpy( rule[ 'J' - 'A' ], "DBBBGEDAAAGEFJ" );
	strcpy( rule[ 'K' - 'A' ], "ALCBKCKBCLA" );
	strcpy( rule[ 'L' - 'A' ], "BKCALCLACKB" );
	strcpy( rule[ 'M' - 'A' ], "MDBMEMDAMEM" );
	strcpy( rule[ 'N' - 'A' ], "NN" );
	strcpy( rule[ 'O' - 'A' ], "AANONBBNONBBNONAA" );

	proc[0]  = A; proc[1]  = B; proc[2]  = C;
	proc[3]  = D; proc[4]  = E;
	proc[ 'M' - 'A' ] = C;
	proc[ 'N' - 'A' ] = C;

	top   = 0;
	st    = 0;
	x     = x0;
	y     = y0;
	delta = PI * d0 / 180.0;
	theta = PI * t0 / 180.0;
	LL    = L0;
	cn    = 0;
	factor= pow( fac, level );

	push( s, 0 );
	return func( hDC, rect, csx, csy, level );
	}


void  A( HDC hDC, LPRECT rect, double csx, double csy )
	{
	theta += delta;
	}

void  B( HDC hDC, LPRECT rect, double csx, double csy )
	{
	theta -= delta;
	}

void  C( HDC hDC, LPRECT rect, double csx, double csy )
	{
	HANDLE savePen;
	double nx, ny;
	double l;

	l = LL / factor;
	nx = x + l * cos( theta );
	ny = y + l * sin( theta );

	savePen = SelectObject(hDC, CreatePen(PS_SOLID, 1, RGB( 0, 255, 0 )));
	SetROP2( hDC, R2_COPYPEN );

	MoveToEx( hDC, rect->left + ( x - csx ) * ratex, rect->bottom - ( y - csy ) * ratey, NULL );
	LineTo( hDC, rect->left + ( nx - csx ) * ratex, rect->bottom - ( ny - csy ) * ratey );

	DeleteObject(SelectObject(hDC,savePen));

	x = nx;
	y = ny;
	}

void  D( HDC hDC, LPRECT rect, double csx, double csy )
	{
	if( st >= ST )
		{
		MessageBox( GetFocus(), (LPSTR)"ST stack overflow !", NULL, MB_OK );
		return;
		}
	XX[st] = x;
	YY[st] = y;
	AA[st++] = theta;
	}

void  E( HDC hDC, LPRECT rect, double csx, double csy )
	{
	if( st == 0 )
		return;
	st --;
	x       = XX[st];
	y       = YY[st];
	theta   = AA[st];
	}

void  DoNothing( HDC hDC, LPRECT rect, double csx, double csy )
	{
	}


/* End of file */
