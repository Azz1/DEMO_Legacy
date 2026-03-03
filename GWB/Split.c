/* split.c */

#include "gwb.h"


#define ABOVE			1
#define BELOW			-1
#define ON			0

#define MAXONVERTICES		100
#define MAXNULLEDGES		100
#define MAXNULLFACES		100

#define MAXEDGESFORVERTEX       100

static HalfEdge * ends[30];
static int 	nend;

static Vertex * soov[ MAXONVERTICES ];
static int      nvex;
static Edge   * sone[ MAXNULLEDGES ];
static int 	 nedg;
static Face   * sonf[ MAXNULLFACES*2 ];
static int 	 nfac;


struct
	{

	HalfEdge * sector;
	int	   cl;

	}nbr[ MAXEDGESFORVERTEX ];

static int 	nnbr;


Edge * getnextnulledge()
	{
	return NULL;
	}

int isloose( HalfEdge * h )
	{
	return 1;
	}

void sortnulledge()
	{
	}

void addsoov( Vertex * v )
	{
	int i;

	for( i = 0; i < nvex; i ++ )
		if( soov[i] == v )
			return;

	soov[ nvex ++ ] = v;
	}


void splitgenerate( Solid * S, vector SP )
	{
	Edge 		* e;
	HalfEdge        * he;
	Vertex		* v1, * v2;
	double 		  d1, d2, t, x, y, z;
	int		  s1, s2;

	nvex = 0;
	for( e = S -> sedges; e != NULL; e = e -> nexte )
		{
		v1 = e -> he1 -> vex;
		v2 = e -> he2 -> vex;
		s1 = comp( (d1 = dist( v1 -> vcoord, SP )), 0.0, EPS );
		s2 = comp( (d2 = dist( v2 -> vcoord, SP )), 0.0, EPS );
		if( s1 == -1 && s2 == 1 || s1 == 1 && s2 == -1 )
			{
			t = d1/(d1-d2);
			x = v1 -> vcoord[0] + t * ( v2 -> vcoord[0] - v1 -> vcoord[0] );
			y = v1 -> vcoord[1] + t * ( v2 -> vcoord[1] - v1 -> vcoord[1] );
			z = v1 -> vcoord[2] + t * ( v2 -> vcoord[2] - v1 -> vcoord[2] );

			lmev( e -> he1, (he = e -> he2 -> nxt), ++ maxv, x, y, z );
			addsoov( he -> prv -> vex );
			}
		else
			{
			if( s1 == 0 ) addsoov( v1 );
			if( s2 == 0 ) addsoov( v2 );
			}
		}
	}

void bisector( HalfEdge * he, vector bisect )
	{
	}

void cleanup( Solid * s )
	{
	}

void getneighborhood( Vertex * vex, vector SP )
	{
	HalfEdge 	* he;
	vector		bisect;
	double		d;

	nnbr = 0;
	he = vex -> vedge;

	do
		{
		nbr[ nnbr ].sector = he;
		d = dist( he -> nxt -> vex -> vcoord, SP );
		nbr[ nnbr ++ ].cl = comp( d, 0.0, EPS );

		if( checkwideness( he ) == 1 )
			{
			bisector( he, bisect );
			nbr[ nnbr ].sector = he;
			d = dist( bisect, SP );
			nbr[ nnbr ++ ].cl = comp( d, 0.0, EPS );
			}
		}while( (he = mate( he ) -> nxt) != vex -> vedge );
	}

void reclassifyonsectors( vector SP )
	{
	Face 	* f;
	vector    c;
	double    d;
	int	  i;

	for( i = 0; i < nnbr; i ++ )
		{
		f = nbr[i].sector -> wloop -> lface;
		cross( c, f -> feq, SP );
		d = dot( c, c );
		if( comp( d, 0.0, EPS*EPS ) == 0 )
			{
			d = dot( f -> feq, SP );
			if( comp( d, 0.0, EPS ) == 1 )
				{
				nbr[i].cl = BELOW;
				nbr[ (i+1) % nnbr ].cl = BELOW;
				}
			else
				{
				nbr[i].cl = ABOVE;
				nbr[ (i+1) % nnbr ].cl = ABOVE;
				}
			}
		}
	}

void reclassifyonedges()
	{
	int 	i;

	for( i = 0; i < nnbr; i ++ )
		{
		if( nbr[i].cl == ON )
			{
			if( nbr[ (nnbr+i-1) % nnbr ].cl == BELOW )
				{
				if( nbr[ (i+1) * nnbr ].cl == BELOW )
					nbr[i].cl = ABOVE;
				else
					nbr[i].cl = BELOW;
				}
			else
				nbr[i].cl = BELOW;
			}
		}
	}

void insertnulledges()
	{
	int 		start, i;
	HalfEdge	* head, * tail;

	i = 0;
	while( !( nbr[i].cl == BELOW && nbr[ (i+1) % nnbr ].cl == ABOVE ) )
		if( ++i == nnbr ) return;

	start = i;
	head = nbr[i].sector;

	while( 1 )
		{
		while( !( nbr[i].cl == ABOVE && nbr[ (i+1) % nnbr ].cl == BELOW ) )
			i = ( i+1 ) % nnbr;

		tail = nbr[i].sector;

		lmev( head, tail, ++ maxv,
				head -> vex -> vcoord[0],
				head -> vex -> vcoord[1],
				head -> vex -> vcoord[2] );

		sone[ nedg ++ ] = head -> prv -> edg;

		while( !( nbr[i].cl == BELOW && nbr[ (i+1) % nnbr ].cl == ABOVE ) )
			{
			i = ( i+1 ) % nnbr;
			if( i == start ) return;
			}
		}
	}

void splitclassify( vector SP )
	{
	int i;

	nedg = 0;
	for( i = 0; i < nvex; i ++ )
		{
		getneighborhood( soov[i], SP );
		reclassifyonsectors( SP );
		reclassifyonedges();
		insertnulledges();
		}
	}

int neighbor( HalfEdge * h1, HalfEdge * h2 )
	{
	return ( h1 -> wloop -> lface == h2 -> wloop -> lface &&
		( ( h1 == h1 -> edg -> he1 && h2 == h2 -> edg -> he2 ) ||
		  ( h1 == h1 -> edg -> he2 && h2 == h2 -> edg -> he1 ) ) );
	}

void join( HalfEdge * h1, HalfEdge * h2 )
	{
	Face * oldf, * newf;

	oldf = h1 -> wloop -> lface;
	newf = ( Face * )NULL;
	if( h1 -> wloop == h2 -> wloop )
		{
		if( h1 -> prv -> prv != h2 )
			newf = lmef( h1, h2->nxt, ++ maxf );
		}
	else
		lmekr( h1, h2 -> nxt );
	if( h1 -> nxt -> nxt != h2 )
		{
		lmef( h2, h1->nxt, ++ maxf );
		if( newf && oldf -> floops -> nextl )
			laringmv( oldf, newf );
		}
	}

void  cut( HalfEdge * he )
	{
	if( he -> edg -> he1 -> wloop == he -> edg -> he2 -> wloop )
		{
		sonf[ nfac ++ ] = he -> wloop -> lface;
		lkemr( he -> edg -> he1, he -> edg -> he2 );
		}
	else
		lkef( he -> edg -> he1, he -> edg -> he2 );
	}

void splitconnect()
	{
	Edge	* nextedge, * getnextnulledge();
	HalfEdge  * h1, * h2, * canjoin();

	nfac = 0;
	sortnulledge();
	while( nextedge = getnextnulledge() )
		{
		if( h1 = canjoin( nextedge -> he1 ) )
			{
			join( h1, nextedge -> he1 );
			if( ! isloose( mate( h1 ) ) )
				cut( h1 );
			}
		if( h2 = canjoin( nextedge -> he2 ) )
			{
			join( h1, nextedge -> he2 );
			if( ! isloose( mate( h2 ) ) )
				cut( h2 );
			}
		if( h1 && h2 )
			cut( nextedge -> he1 );
		}
	}

HalfEdge * canjoin( HalfEdge * he )
	{
	HalfEdge 	* ret;
	int		  i, j;

	for( i = 0; i < nend; i ++ )
		if( neighbor( he, ends[i] ) )
			{
			ret = ends[i];
			for( j = i + 1; j < nend; j ++ )
				ends[ j - 1 ] = ends[ j ];
			nend --;
			return ret;
			}

	ends[ nend ++ ] = he;
	return (HalfEdge *) NULL;
	}

void domovefac( Face * f, Solid * s )
	{
        Loop 		* l;
	HalfEdge 	* he;
	Face 		* f2;

	dellist( FACE, (Node *)f, (Node *)f -> fsolid );
	addlist( FACE, (Node *)f, (Node *)s );

	l = f -> floops;
	while( l )
		{
		he = l -> ledg;

		do
			{

			f2 = mate(he) -> wloop -> lface;
			if( f2 -> fsolid != s )
				movefac( f2, s );

			}while( (he = he -> nxt) != l -> ledg );

		l = l -> nextl;
		}
	}

void movefac( Face * f, Solid * s )
	{
	if( Generatelog )
		addeulerop( MOVEFAC, s -> solidno,
			f -> faceno, f -> fsolid -> solidno,
			0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0 );
	domovefac( f, s );
	}

void classify( Solid * S, Solid * Above, Solid * Below )
	{
	int i;

	for( i = 0; i < nfac; i ++ )
		{
		movefac( sonf[ i ], Above );
		movefac( sonf[ nfac+i ], Below );
		}
	}

void splitfinish( Solid * S, Solid ** Above, Solid ** Below )
	{
	int i;

	for( i = 0; i < nfac; i ++ )
		sonf[ nfac+i ] = lmfkrh( sonf[i] -> floops -> nextl, ++ maxf );

	* Above = ( Solid * ) New(NULL, SOLID );
	* Below = ( Solid * ) New(NULL, SOLID );

	classify( S, * Above, * Below );
	cleanup( * Above );
	cleanup( * Below );
	}

/* user tools */
void split( Solid * S, Solid ** Above, Solid ** Below, vector SP )
	{
	Face 	* f;

	for( f = S -> sfaces; f != NULL; f = f -> nextf )
		faceeq( f -> flout, f -> feq );

	getmaxnames( S -> solidno );
	splitgenerate( S, SP );
	splitclassify( SP );

	if( nedg == 0 )
		{
		sprintf( msg, "split: no intersections found" );
		MessageBox( GetFocus(), (LPSTR)msg, "Error", MB_OK );
		return;
		}

	splitconnect();
	splitfinish( S, Above, Below );
	}


/* End of file */