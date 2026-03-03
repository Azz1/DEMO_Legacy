// Node.h: interface for the Node class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_NODE_H__6A78D461_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_)
#define AFX_NODE_H__6A78D461_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afx.h>

class myNode  
{
public:
	// Position
	float x,y,z;

	CString lbl;
	float weight;

	myNode();
	myNode(CString l);
	virtual ~myNode();

    bool operator ==(const myNode &n);
};

#endif // !defined(AFX_NODE_H__6A78D461_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_)
