/*
 * Pane.c
 */

#include <stdio.h>
#include <string.h>
#include "gwb.h"

void Pane( Id sn, FILE * fp )
	{
	Solid 		* s;
	HalfEdge    * first, * cfirst, * last, * scan;
	vector 		v;

	int 		i, j, nx, ny;
	float 	stepx, stepy, val;
	double 	sx, sy;
	Id      	prev;

	fscanf( fp, "%d %d %f %f", &nx, &ny, &stepx, &stepy );

	sx = - ( nx - 1 ) * stepx / 2.0;
	sy = - ( ny - 1 ) * stepy / 2.0;

	v[0] = sx;
	v[1] = sy;
	fscanf( fp, "%f", &val );
	v[2] = val;

	s = mvfs( sn, 1, 1, v[0], v[1], v[2] );
	prev  = 1;
	getmaxnames( sn );

	for( i = 1; i < nx; i ++ )
		{
		v[0] = sx + stepx * i;
		fscanf( fp, "%f", &val );
		v[2] = val;
		smev( sn, 1, prev, ++ maxv, v[0], v[1], v[2] );
		prev 	= maxv;
		}

	getmaxnames( s -> solidno );
	last = s -> sfaces -> floops -> ledg;

	while( last -> edg != last -> nxt -> edg ) last = last -> nxt;
	first = last -> nxt;

	while( first -> edg != first -> nxt -> edg ) first = first -> nxt;
	cfirst  = first; 		/* Attention ! */

	for( j = 1; j < ny; j ++ )
		{
		i    = 0;
		v[0] = sx;
		v[1] = sy + stepy * j;
		fscanf( fp, "%f", &val );
		v[2] = val;
		lmev( cfirst -> nxt, cfirst -> nxt, ++ maxv, v[0], v[1], v[2] );
		scan  = cfirst -> nxt;

		while( scan != last -> nxt )
			{
			i ++;
			v[0] = sx + stepx * i;
			fscanf( fp, "%f", &val );
			v[2] = val;
			lmev( scan -> prv, scan -> prv, ++ maxv, v[0], v[1], v[2] );
			lmef( scan -> prv -> prv, scan -> nxt, ++ maxf );

			scan = mate( scan -> nxt -> nxt );
			}

		last   = scan;
		cfirst = mate( cfirst -> nxt -> nxt );
		}
	}

/* End od file */
