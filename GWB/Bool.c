/* bool.c */

#include "gwb.h"

#define OUT			-1
#define IN			1
#define ON			0

#define MAXONVERTICES		100
#define MAXNULLEDGES		100
#define MAXNULLFACES		100

#define MAXSECTORS	        100

struct
	{

	Vertex	* va, * vb;

	}sonvv[ MAXONVERTICES ];

static int      nvex;

struct
	{

	Vertex	* v;
	Face 	* f;

	} sonva[ MAXONVERTICES ], sonvb[ MAXONVERTICES ];

static int nvexa, nvexb;

static Edge   * sonea[ MAXNULLEDGES ], * soneb[ MAXNULLEDGES ];
static int 	 nedga, nedgb;

static Face   * sonfa[ MAXNULLFACES*2 ], * sonfb[ MAXNULLFACES*2 ]
static int 	 nfaca, nfacb;

struct nb
	{

	HalfEdge * he;
	vector	   ref1;
	vector	   ref2;
	vector	   ref12;

	} nba[ MAXSECTORS ], nbb[ MAXSECTORS ];

static int 	nnba, nnbb;

struct
	{

	int 	secta, sectb;
	int 	s1a, s2a;
	int 	s1b, s2b;
	int 	intersect;

	} sectors[ MAXSECTORS ];

extern HANDLE hLibInst;

static int nsectors;

static HalfEdge * endsa[ 30 ];
static HalfEdge * endsb[ 30 ];
static int nenda;
static int nendb;

extern HalfEdge * hithe;
extern Vertex   * hitvertex;

void dovertexonface( Vertex * v, Face * f, int BvsA )
	{
	int count;

	if( (count = contfv( f, v )) == 1 )
		addsovf( v, f, BvsA );
	else if( count == 2 )
		{
		lmev( hithe, mate( hithe ) -> nxt, ++ maxv,
			v -> vcoord[0], v -> vcoord[1], v -> vcoord[2] );
		addsovv( v, hithe -> vex, BvsA );
		}
	else if( count == 3 )
		addsovv( v, hitvertex, BvsA );
	}

void  dosetopgenerate( Edge * e, Face * f, int BvsA )
	{
	Vertex * v1, * v2;
	double d1, d2, t, x, y, z;
	int    s1, s2, count;

	v1 = e -> he1 -> vex;
	v2 = e -> he2 -> vex;
	s1 = comp( (d1 = dist( v1 -> vcoord, f -> feq )), 0.0, EPS );
	s2 = comp( (d2 = dist( v2 -> vcoord, f -> feq )), 0.0, EPS );

	if( s1 == -1 && s2 == 1 || s1 == 1 && s2 == -1 )
		{
		t = d1/(d1-d2);
		x = v1 -> vcoord[0] + t * ( v2 -> vcoord[0] - v1 -> vcoord[0] );
		y = v1 -> vcoord[1] + t * ( v2 -> vcoord[1] - v1 -> vcoord[1] );
		z = v1 -> vcoord[2] + t * ( v2 -> vcoord[2] - v1 -> vcoord[2] );

		if( (count = contfp( f, x, y, z )) > 0 )
			{
			lmev( e -> he1, e -> he2 -> nxt, ++ maxv, x, y, z );

			if( count == 1 )
				addsovf( e -> he1 -> vex, BvsA );
			else if( count == 2 )
				{
				lmev( hithe, mate( hithe ) -> nxt, ++ maxv, x, y, z );
				addsovv( e -> he1 -> vex, hithe -> vex, BvsA );
				}
			else if( count == 3 )
				addsovv( e -> he1 -> vex, hitvertex, BvsA );

			processedge( e -> he1 -> prv -> edg, f -> fsolid, BvsA );
			}
		}
	else
		{
		if( s1 == 0 ) dovertexonface( v1, f, BvsA );
		if( s2 == 0 ) dovertexonface( v2, f, BvsA );
		}

	}

void processedge( Edge * e, Solid * s, int BvsA )
	{
	Face * f;

	for( f = s -> sfaces; f != NULL; f = f -> nextf )
		dosetopgenerate( e, f, BvsA );
	}


void setopgenerate( Solid * A, Solid * B )
	{
	Edge 		* e;

	nvex = nvexa = nvexb = 0;
	for( e = A -> sedges; e != NULL; e = e -> nexte )
		processedge( e, B, 0 );

	for( e = B -> sedges; e != NULL; e = e -> nexte )
		processedge( e, A, 1 );
	}

int nbrpreproc( Vertex * v, struct nb n[] )
	{
	vector		  bisec;
	HalfEdge	* he;
	int 		  i;

	i = 0;
	he = v -> vedge;

	do
		{

		n[i].he = he;
		vecminus( n[i].ref1, he -> prv -> vex -> vcoord, he -> vex -> vcoord );
		vecminus( n[i].ref2, he -> prv -> vex -> vcoord, he -> vex -> vcoord );
		cross( n[i].ref12, n[i].ref1, n[i].ref2 );

		if( vecnull( n[i].ref12, EPS ) ||
			(dot( n[i].ref12, he -> wloop -> lface -> feq ) > 0.0) )
			{
			if( vecnull( n[i].ref12, EPS ) )
				inside( he, bisec );
			else
				{
				vecplus( bisec, n[i].ref1, n[i].ref2 );
				bisec[0] = -bisec[0];
				bisec[1] = -bisec[1];
				bisec[2] = -bisec[2];
				}

			n[ i+1 ].he = he;

			veccopy( n[ i+1 ].ref2, n[i].ref2 );
			veccopy( n[ i+1 ].ref1, bisec );
			veccopy( n[ i ].ref2, bisec );

			cross( n[ i ].ref12,   n[ i ].ref1,   n[ i ].ref2 );
			cross( n[ i+1 ].ref12, n[ i+1 ].ref1, n[ i+1 ].ref2 );

			i ++;
			}
		i ++;

		} while( (he = mate(he) -> nxt) != v -> vedge);

	return i;
	}

int  sctrwithin( vector dir, vector ref1, vector ref2, vector ref12 )
	{
	vector c1, c2;
	int    t1, t2;

	cross( c1, dir, ref1 );
	if( vecnull( c1, EPS ) )
		return ( dot( ref1, dir ) > 0.0 );

	cross( c2, ref2, dir );
	if( vecnull( c2, EPS ) )
		return ( dot( ref2, dir ) > 0.0 );

	t1 = comp( dot( c1, ref12 ), 0.0, EPS );
	t2 = comp( dot( c2, ref12 ), 0.0, EPS );

	return ( t1 < 0 && t2 < 0 );
	}

int  sectortest( int i, int j )
	{
	vector   intrs;
	HalfEdge * h1, * h2;
	int 	 c1, c2;

	h1 = nba[i].he;
	h2 = hbb[j].he;

	cross( intrs, h1 -> wloop -> lface -> feq, h2 -> wloop -> lface -> feq );
	if( vecnull( intrs, EPS ) )
		return sectoroverlap( h1, h2 );

	c1 = sctrwithin( intrs, nba[i].ref1, nba[i].ref2, nba[i].ref12 );
	c2 = sctrwithin( intrs, nbb[j].ref1, nbb[j].ref2, nbb[j].ref12 );
	if( c1 && c2 )
		return 1;
	else
		{
		intrs[0] = - intrs[0];
		intrs[1] = - intrs[1];
		intrs[2] = - intrs[2];

		c1 = sctrwithin( intrs, nba[i].ref1, nba[i].ref2, nba[i].ref12 );
		c2 = sctrwithin( intrs, nbb[j].ref1, nbb[j].ref2, nbb[j].ref12 );
		if( c1 && c2 )
			return 1;
		}

	return 0;
	}

void setopgetneighborhood( Vertex * va, Vertex * vb )
	{
	HalfEdge 	* ha, * hb;
	double 		  d1, d2, d3, d4;
	int 		  na, nb, i, j;

	nnba = ndrpreproc( va, nba );
	nnbb = ndrpreproc( vb, nbb );
	nsectors = 0;

	for( i = 0; i < nnba; i ++ )
		{
		for( j = 0; j < nnbb; j ++ )
			{
			if( sectortest( i, j ) )
				{
				sectors[ nsectors ].secta = i;
				sectors[ nsectors ].sectb = j;

				d1 = dot( nbb[j].he -> wloop -> lface -> feq, nba[i].ref1 );
				d2 = dot( nbb[j].he -> wloop -> lface -> feq, nba[i].ref2 );
				d3 = dot( nba[i].he -> wloop -> lface -> feq, nbb[j].ref1 );
				d4 = dot( nba[i].he -> wloop -> lface -> feq, nbb[j].ref2 );

				sectors[ nsectors ].s1a = comp( d1, 0.0, EPS );
				sectors[ nsectors ].s2a = comp( d2, 0.0, EPS );
				sectors[ nsectors ].s1b = comp( d3, 0.0, EPS );
				sectors[ nsectors ].s2b = comp( d4, 0.0, EPS );
				sectors[ nsectors ++ ].intersect = 1;
				}
			}
		}
	}

void sreclsectors( int op )
	{
	HalfEdge  *ha, *hb;
	int 	   i, j, nonopposite, newsa, newsb;
	int 	   secta, prevsecta, nextsecta;
	int	   sectb, prevsectb, nextsectb;

	for( i = 0; i < nsectors; i ++ )
		{
		if( sectors[i].s1a == ON && sectors[i].s2a == ON
			&& sectors[i].s1b == ON && sectors[i].s2b == ON )
			{
			secta = sectors[i].s1a;
			sectb = sectors[i].s1b;
			prevsecta = ( secta == 0 )? nnba-1 : secta-1;
			prevsectb = ( sectb == 0 )? nnbb-1 : sectb-1;
			nextsecta = ( secta == nnba-1 )? 0 : secta+1;
			nextsectb = ( sectb == nnbb-1 )? 0 : sectb+1;

			ha = nba[secta].he;
			hb = nbb[sectb].he;

			nonopposite = vecequal( ha -> wloop -> lface -> feq,
						hb -> wloop -> lface -> feq,
						EPS );
			if( nonopposite )
				{
				newsa = ( op == UNION )? OUT : IN;
				newsb = ( op == UNION )? IN : OUT;
				}
			else
                        	{
				newsa = ( op == UNION )? IN : OUT;
				newsb = ( op == UNION )? OUT : IN;
				}
			for( j = 0; j < nsectors; j ++ )
				{
				if( sectors[j].secta == prevsecta &&
					sectors[j].sectb == sectb )
					if( sectors[j].s1a != ON )
						sectors[j].s2a = newsa;

				if( sectors[j].secta == nextsecta &&
					sectors[j].sectb == sectb )
					if( sectors[j].s2a != ON )
						sectors[j].s1a = newsa;

				if( sectors[j].secta == secta &&
					sectors[j].sectb == prevsectb )
					if( sectors[j].s1b != ON )
						sectors[j].s2b = newsb;

				if( sectors[j].secta == secta &&
					sectors[j].sectb == nextsectb )
					if( sectors[j].s2b != ON )
						sectors[j].s1b = newsb;

				if( sectors[j].s1a == sectors[j].s2a &&
					(sectors[j].s1a == IN ||
					 sectors[j].s1a == OUT) )
					sectors[j].intersect = 0;

				if( sectors[j].s1b == sectors[j].s2b &&
					(sectors[j].s1b == IN ||
					 sectors[j].s1b == OUT) )
					sectors[j].intersect = 0;
				}

			sectors[i].s1a = sectors[i].s2a = newsa;
			sectors[i].s1b = sectors[i].s2b = newsb;
			sectors[i].intersect = 0;
			}
		}
	}

void separ1( HalfEdge * from, HalfEdge * to, int type )
	{
	lmev( from, to, ++ maxv,
		from -> vex -> vcoord[0],
		from -> vex -> vcoord[1],
		from -> vex -> vcoord[2] );

	if( type == 0 )
		sonea[ nedga ++ ] = from -> prv -> edg;
	else
		soneb[ nedgb ++ ] = from -> prv -> edg;
	}

void separ2( HalfEdge * he, int type )
	{
	HalfEdge * tmp;

	separ1( he, he, type );
	}

void sinsertnulledges()
	{
	HalfEdge	* ha1, * ha2, * hb1, * hb2;
	int 		i = 0;

	while( 1 )
		{
		while( sectors[i].intersect == 0 )
			if( ++ i == nsectors )
				return;

		if( sectors[i].s1a == OUT )
			ha1 = nba[ sectors[i].secta ].he;
		else
			ha2 = nba[ sectors[i].secta ].he;

		if( sectors[i].s1b == IN )
			hb1 = nbb[ sectors[i++].sectb ].he;
		else
			hb2 = nbb[ sectors[i++].sectb ].he;

                while( sectors[i].intersect == 0 )
			if( ++ i == nsectors )
				return;

		if( sectors[i].s1a == OUT )
			ha1 = nba[ sectors[i].secta ].he;
		else
			ha2 = nba[ sectors[i].secta ].he;

		if( sectors[i].s1b == IN )
			hb1 = nbb[ sectors[i++].sectb ].he;
		else
			hb2 = nbb[ sectors[i++].sectb ].he;

		if( ha1 == ha2 )
			{
			separ2( ha1, 0 );
			separ1( hb1, hb2, 1 );
			}
		else if( hb1 == hb2 )
			{
			separ2( hb1, 1 );
			separ1( ha2, ha1, 0 );
			}
		else
                	{
			separ1( ha2, ha1, 0 );
			separ1( hb1, hb2, 1 );
			}
		if( i == nsectors )
			return;
		}
	}

void  vexvexclassify( Vertex * va, Vertex * vb, int op )
	{
	setopgetneighborhood( va, vb );
	sreclsectors( op );
	srecledges( op );
	sinsertnulledges();
	}

void setopclassify( int op )
	{
	int i;

	nedga = nedgb = 0;

	for( i = 0; i < nvexa; i ++ )
		vexfacclassify( sonva[i].v, sonva[i].f, op, 0 );

	for( i = 0; i < nvexb; i ++ )
		vexfacclassify( sonvb[i].v, sonvb[i].f, op, 1 );

	for( i = 0; i < nvex; i ++ )
		vexvexclassify( sonvv[i].va, sonvv[i].vb, op );
	}


int scanjoin( HaleEdge * hea, HalfEdge * heb, HalfEdge ** reta, HalfEdge ** retb )
	{
	int  i, j;

	for( i = 0; i < nenda; i ++ )
		{
		if( neighbor( hea, endsa[i] ) && neighbor( heb, endsb[i] ) )
			{
			* reta = endsa[i];
			* retb = endsb[i];

			for( j = i + 1; j < nenda; j ++ )
				{
				endsa[j-1] = endsa[j];
				endsb[j-1] = endsb[j];
				}
			nenda --;
			nendb --;

			return 1;
			}
		}
	endsa[ nenda ++ ] = hea;
	endsb[ nendb ++ ] = heb;

	* reta = NULL;
	* retb = NULL;

	return 0;
	}

void setopconnect()
	{
	Edge	* nextedgea, * nextedgeb;
	HalfEdge  * h1a, * h1b, * h2a, h2b;

	nfaca = nfacb = 0;
	ssortnulledge();

	while( sgetnextnulledge( &nextedgea, &nextedgeb ) )
		{
		if( scanjoin( nextedgea -> he1, nextedgeb -> he2, & h1a, & h2b ) )
			{
			join( h1a, nextedgea -> he1 );
			if( ! isloosea( mate( h1a ) ) )
				cuta( h1a );

			join( h2b, nextedgeb -> he2 );
			if( ! isloosea( mate( h2b ) ) )
				cuta( h2b );
			}

		if( scanjoin( nextedgea -> he2, nextedgeb -> he1, & h2a, & h1b ) )
			{
			join( h2a, nextedgea -> he2 );
			if( ! isloosea( mate( h2a ) ) )
				cuta( h2a );

			join( h1b, nextedgeb -> he1 );
			if( ! isloosea( mate( h1b ) ) )
				cuta( h1b );
			}

		if( h1a && h1b && h2a && h2b )
			{
			cuta( nextedgea -> he1 );
			cutb( nextedgeb -> he1 );
			}
		}
	}

void setopfinish( Solid * A, Solid * B, Solid ** res, int op )
	{
	int i, j, inda, indb;

	inda = ( op == INTERSECT )? nfaca : 0;
	indb = ( op == UNION )? 0 : nfacb;

	* res = ( Solid * ) New(SOLID, NULL );

	for( i = 0; i < nfaca; i ++ )
		{
		sonfa[ nfaca+i ] = lmfkrh( sonfa[i] -> floops -> nextl, ++ maxf );
		sonfb[ nfacb+i ] = lmfkrh( sonfb[i] -> floops -> nextl, ++ maxf );
		}

	if( op == DIFFERENCE )
		revert( B );

	for( i = 0; i < nfaca; i ++ )
		{
		movefac( sonfa[ i+inda ], * res );
		movefac( sonfb[ i+indb ], * res );
		}

	cleanup( * res );

	for( i = 0; i < nfaca; i ++ )
		{
		lkfmrh( sonfa[ i+inda ], sonfb[ i+indb ] );
		loopglue( sonfa[ i+inda ] );
		}
	}


/* user tools */
int setop( Solid * A, Solid * B, Solid ** res, int op )
	{
	Face 	* f;

	for( f = A -> sfaces; f != NULL; f = f -> nextf )
		faceeq( f -> flout, f -> feq );

	for( f = B -> sfaces; f != NULL; f = f -> nextf )
		faceeq( f -> flout, f -> feq );

	getmaxnames( A );
	updmaxnames( B );
	setopgenerate( A, B );
	setopclassify( op );

	if( nedga == 0 )
		{
		sprintf( msg, "setop: no intersections found" );
		MessageBox( GetFocus(), (LPSTR)msg, "Error", MB_OK );
		return 0;
		}

	setopconnect();
	setopfinish( A, B, res, op );

	return 1;
	}


/* End of file */
