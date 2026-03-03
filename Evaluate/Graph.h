// Graph.h: interface for the Graph class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_GRAPH_H__6A78D463_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_)
#define AFX_GRAPH_H__6A78D463_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxwin.h>
#include <afxext.h>
#include <afxtempl.h>
#include "Edge.h"

class myGraph  
{
public:
	CArray<myNode,myNode> Nodes;
    CArray<myEdge,myEdge> Edges;

	BOOL hasdir;			// false-no direct true-DAG

	myGraph();
	virtual ~myGraph();

	virtual void InitGraph();
	void Dump(CString path);
	void Load(CString path);

	int AddNode(CString l);
    int LocateNode(CString l);
    void DelNode(CString l);
    void DelNode(int i);

	int AddEdge(CString l, myNode &m, myNode &n);
    int LocateEdge(CString l);
    int LocateEdge(myNode &m, myNode &n);
    void DelEdge(CString l);
    void DelEdge(int i);

	virtual void ShowGraph(CDC * dc, LPRECT rect);
private:
	void paintEdge(CDC *dc, LPRECT rect, int i);
	void paintNode(CDC * dc, LPRECT rect, int i);
};

#endif // !defined(AFX_GRAPH_H__6A78D463_C983_11D5_AA0A_0080C8CA42CB__INCLUDED_)
