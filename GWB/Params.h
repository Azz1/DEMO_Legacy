#include  <stdio.h>

#define SOLID		0
#define FACE		1
#define LOOP		2
#define HALFEDGE	3
#define EDGE		4
#define VERTEX		5

#define X		0
#define Y		1
#define Z		2

#define PLUS		0
#define MINUS		1

#define mate(he)	(((he) == (he) -> edg -> he1)? (he) -> edg -> he2 : (he) -> edg -> he1)

/* UnDo definations */
#define MVFS		0
#define KVFS		1
#define MEV 		2
#define KEV 		3
#define MEF 		4
#define KEF 		5
#define KEMR		6
#define MEKR		7
#define KFMRH		8
#define MFKRH		9
#define RINGMV		10
#define REVERT		11
#define MODIFYNAMES	12
#define MOVEFAC		13

/* global variables */
extern  Solid	*firsts;
extern  Id      maxs;
extern  Id	maxf;
extern  Id	maxv;

/* End of file */

