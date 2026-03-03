// Edge.h: interface for the Edge class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_EDGE_H__6A78D462_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_)
#define AFX_EDGE_H__6A78D462_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Node.h"

class myEdge  
{
public:

    myNode n0, n1;
	CString lbl;
	float stress;

	myEdge();
	myEdge(CString l, myNode &m, myNode &n);
	virtual ~myEdge();

};

#endif // !defined(AFX_EDGE_H__6A78D462_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_)
