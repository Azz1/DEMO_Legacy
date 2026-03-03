/* undo.c */

#include "gwb.h"
#include <stdlib.h>

#define MAXUNDO         100

static int TransactionLog[ MAXUNDO ];
static int TransactionTop = 0;
static int TransactionBottom = 0;
static int TransactionDepth = 0;

EulerOp  * OpHead;
int        OpCount;
int        Generatelog;

void addeulerop( char opcode, Id solidno, Id ip1, Id ip2, Id ip3, Id ip4, Id ip5, Id ip6, double fp1, double fp2, double fp3, double fp4 )
	{
	}

void BeginTransaction()
	{
	if( TransactionDepth ++ > 0 )
		return;

	TransactionLog[ TransactionTop ] = OpCount;
	TransactionTop ++;

	if( TransactionTop == MAXUNDO )
		TransactionTop = 0;

	if( TransactionTop == TransactionBottom )
		{
		TransactionBottom ++;
		if( TransactionBottom == MAXUNDO )
			TransactionBottom = 0;
		}

	Generatelog = 1;
	}

void EndTransaction()
	{
	if( TransactionDepth > 0 )
		TransactionDepth --;
	}

void UnDoTransaction()
	{
/*
	int nops;

	if( UnDoTop == UnDoBottom )
		return;

	UnDoTop --;

	if( UNDoTop < 0 )
		UnDoTop = MAXUNDO;

	nops = UnDoRecs[ UNDoTop ].modelops;

	while( OpCount > nops )
		undoop();

	TransactionDepth = 0;
*/
	}

Solid * undoop()
	{
	Solid           * s;
	EulerOp         * op;
	int             Generatelog_save;

	Generatelog_save = Generatelog;
	Generatelog = 0;
	op = OpHead;
	if( op )
		{
		OpHead = op -> opnext;
		s = applyop(op);
		free( op );
		OpCount --;
		}
	else
		s = NULL;

	Generatelog = Generatelog_save;

	return s;
	}

Solid * applyop( EulerOp * op )
	{
	Solid * s, * s2;

	if( op -> solidno > -1 && op != MVFS )
		s = getsolid( op -> solidno );

	s2 = s;
	switch( op -> opcode )
		{
		case RINGMV:
			ringmv( s, op -> ip1, op -> ip2, op -> ip3, op -> ip4, op -> ip5 );
			break;
		case REVERT:
			revert( s );
			break;
		case MODIFYNAMES:
			modifynames( s, op -> ip1, op -> ip2 );
			break;
		case MOVEFAC:
			movefac( fface( s, op -> ip1 ), getsolid( op -> ip2 ) );
			redo( s );
			redo( getsolid( op -> ip2 ) );
			break;
		case MVFS:
			s2 = mvfs( op -> solidno, op -> ip1, op -> ip2, op -> fp1, op -> fp2, op -> fp3 );
			break;
		case KVFS:
			kvfs( op -> solidno );
			s2 = NULL;
			break;
		/* ......................... */
		}

	return s2;
	}

void redo( Solid * s )
	{
	}

void modifynames( Solid * s, Id c1, Id c2 )
	{
	}

void revert( Solid * s )
	{
	}


/* End of file */
