/* file.c -- file operation methods */

#include "gwb.h"

void writeop( EulerOp * op, FILE * fp )
	{
	}

void readop( FILE * fp, EulerOp * op )
	{
	}

void invert( Solid *s, FILE *file )
	{
	int Generatelog_save, OpCount_save;

	Generatelog_save = Generatelog;
	Generatelog = 1;
	OpCount_save = OpCount;

	remedg( s );
	remfac( s );

	while( OpCount > OpCount_save )
		{
		writeop( OpHead, file );
		undoop();
		}

	Generatelog = Generatelog_save;
	}

void remedg( Solid * s )
	{
	Edge	* e;
	Loop	* l1, * l2;

	while( e = nextedge( s ) )
		{
		l1 = e -> he1 -> floops;
		l2 = e -> he2 -> floops;

		if( l1 == l2 )
			{
			if( e -> he1 -> nxt == e -> he2 )
				lkev( e -> he2, e -> he1 );
			else if( e -> he2 -> nxt == e -> he1 )
				lkev( e -> he1, e -> he2 );
			else
				lkemr( e -> he1, e -> he2 );
			}
		else if( l1 -> lface != l2 -> lface )
			lkef( e -> he1, e -> he2 );
		else
			lmfkrh( l1 -> lface, ( l1 == l1 -> lface -> flout )? l1 : l2 );
		}
	}

void remfac( Solid * s )
	{
	Face	* f1, * f2;
	Loop	* out, * ring;

	f1 = s -> sfaces;
	while( f1 )
		{
		out = f1 -> flout;
		ring = f1 -> floops;

		while( f1 -> floops -> nextl )
			{
			if( ring != out )
				{
				lmekr( out -> ledg, ring -> ledg );
				lkev( out -> ledg, ring -> ledg );
				ring = f1 -> floops;
				}
			else
				ring = ring -> nextl;
			}
		f1 = f1 -> nextf;
		}
	f1 = s -> sfaces;
	while( f2 = f1 -> nextf )
		{
		lkfmrh( f1, f2 );
		lmekr( f1 -> floops -> ledg, f1 -> floops -> nextl -> ledg );
		lkev( f1 -> floops -> ledg, f1 -> floops -> nextl -> ledg );
		}
	}

Solid * iread( char * filename )
	{
	FILE	* file;
	Solid 	* s;
	EulerOp	op;

	if( (file = fopen( filename, "r" )) == NULL )
		{
		fprintf( stderr, "iread: File open error.\n" );
		exit( 1 );
		}

	while( readop( file, &op ) )
		s = applyop( s, op );

	fclose( file );

	return s;
	}


/* End of file */
