#include <stdio.h>
#include <math.h>

#define PI 	3.14159265
#define NX      50
#define NY      50

typedef struct
	{
	int   nx, ny;
	float stepx, stepy;
	} FRAME;

FRAME  frame;

void Method1( FILE * fp )
	{
	int   i, j;
	double x, y;
	float val;

	printf( "Generating ...\n" );

	fprintf( fp, "Wave %d %d %f %f\n", frame.nx, frame.ny, frame.stepx, frame.stepy );
	for( j = 0; j < frame.ny; j ++ )
		{
		y = (j-frame.ny/2) * PI / 3.0;

		for( i = 0; i < frame.nx; i ++ )
			{
			x = (i-frame.nx/2) * PI / 3.0;
			val = 30.0 * exp( - sqrt( x*x + y*y )/15.0 ) * cos( sqrt( x*x + y*y ) );
			fprintf( fp, "%f\t", val );
			}
		fprintf( fp, "\n" );
		}
	}

void Method2( FILE * fp )
	{
	int   i, j;
	double x, y;
	float val;

	printf( "Generating ...\n" );

	fprintf( fp, "Function %d %d %f %f\n", frame.nx, frame.ny, frame.stepx, frame.stepy );
	for( j = 0; j < frame.ny; j ++ )
		{
		y = (j-frame.ny/2) * PI / 3.0;

		for( i = 0; i < frame.nx; i ++ )
			{
			x = (i-frame.nx/2) * PI / 3.0;
			val = 60.0 * cos( x/6 ) * sin( y/6 ) ;
			fprintf( fp, "%f\t", val );
			}
		fprintf( fp, "\n" );
		}
	}

void Method3( FILE * fp )
	{
	int   i, j;
	double x, y;
	float val;

	printf( "Generating ...\n" );

	fprintf( fp, "Function %d %d %f %f\n", frame.nx, frame.ny, frame.stepx, frame.stepy );
	for( j = 0; j < frame.ny; j ++ )
		{
		y = (j-frame.ny/2) * PI / 3.0;

		for( i = 0; i < frame.nx; i ++ )
			{
			x = (i-frame.nx/2) * PI / 3.0;
			val = 200.0 * exp( - sqrt( x*x + y*y )/10 ) * sin( x * y / 25.0 );
			fprintf( fp, "%f\t", val );
			}
		fprintf( fp, "\n" );
		}
	}

void main()
	{
	FILE * fp;

	frame.nx = frame.ny = 50;
	frame.stepx = frame.stepy = 10;

	if( (fp = fopen("i:\\zlc\\demo\\func1.pan", "w")) == NULL )
		{
		fprintf( stderr, "Error open file %s !\n", "plane.pan" );
		exit( -1 );
		}

	Method3( fp );

	printf( "Generate OK !\n" );

	fclose( fp );
	}
