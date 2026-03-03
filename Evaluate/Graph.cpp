// Graph.cpp: implementation of the Graph class.
//
//////////////////////////////////////////////////////////////////////

#include <fstream.h>
#include <math.h>
#include "Graph.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

myGraph::myGraph()
{
   hasdir = false;
}

myGraph::~myGraph()
{
   Nodes.RemoveAll();
   Edges.RemoveAll();
}

void myGraph::InitGraph()
{
	Load("test.gph");
}

int myGraph::AddNode(CString l)
{
	myNode n(l);
	Nodes.Add(n);
	return Nodes.GetSize();
}

int myGraph::LocateNode(CString l)
{
	for( int i=0 ; i<Nodes.GetSize(); i++ )
	{
		if(Nodes[i].lbl == l ) return i;
	}
	return -1;
}

void myGraph::DelNode(CString l)
{
	int i = LocateNode(l);
	DelNode( i );
}

void myGraph::DelNode(int i)
{
	if( i >= 0 ) 
	{
		for( int j=0; j<Edges.GetSize(); j++)
		{
			if(Edges[j].n0 == Nodes[i] || Edges[j].n1 == Nodes[i] )
				DelEdge(j);
		}
		Nodes.RemoveAt(i,1);
	}
}

int myGraph::AddEdge(CString l, myNode &m, myNode &n)
{
	myEdge e(l,m,n);
	Edges.Add(e);
	return Edges.GetSize();
}

int myGraph::LocateEdge(CString l)
{
	for( int i=0 ; i<Edges.GetSize(); i++ )
	{
		if(Edges[i].lbl == l ) return i;
	}
	return -1;
}

int myGraph::LocateEdge(myNode &m, myNode &n)
{
	for( int i=0 ; i<Edges.GetSize(); i++ )
	{
		if(Edges[i].n0 == m && Edges[i].n1 == n) return i;
	}
	return -1;
}

void myGraph::DelEdge(CString l)
{
	int i = LocateEdge(l);
	DelEdge( i );
}

void myGraph::DelEdge(int i)
{
	if( i >= 0 )
	{
		Edges.RemoveAt(i,1);
	}
}

void myGraph::ShowGraph(CDC * dc, LPRECT rect)
{
	int i;

	for (i = 0 ; i < Edges.GetSize() ; i++) 
	{
		paintEdge(dc,rect,i);
	}

	for (i = 0 ; i < Nodes.GetSize() ; i++) 
	{
	    paintNode(dc, rect, i);
	}
}

void myGraph::Load(CString path)
{
	int step=0, cnt;
	char buf[100], l1[100], l2[100];

    Nodes.RemoveAll();
    Edges.RemoveAll();
    try{
		fstream fs(path,ios::in,filebuf::sh_read);      
		while( ! fs.eof() )
		{
			fs.getline(buf,255);
			if(strlen(buf) == 0 || buf[0] == '#') continue;
			if(strncmp(buf,"[Nodes]",7) == 0 || strncmp(buf,"[Edges]",7) == 0 || strncmp(buf,"[DEdges]",8) == 0)
			{
  			    if(strncmp(buf,"[Edges]",7) == 0)
					hasdir = false;
				else if(strncmp(buf,"[DEdges]",8) == 0)
					hasdir = true;
				step ++;
				continue;
			}
			if(step == 1)
			{
				myNode n;
				cnt = sscanf(buf,"%s %f %f %f %f",n.lbl,
						&(n.weight),
						&(n.x),
						&(n.y),
						&(n.z));
				if( cnt==5 ) Nodes.Add(n);
			}
			else if(step == 2)
			{
				myEdge eg;
 				cnt = sscanf(buf,"%s %s %s %f", eg.lbl,
								l1,
								l2,
								&(eg.stress));
				if( cnt==4 ) 
				{
				  eg.n0 = Nodes[LocateNode(l1)];
				  eg.n1 = Nodes[LocateNode(l2)];
				  Edges.Add(eg);
				}
			}
		}
    }
    catch(CFileException* e){
	   throw;
    }
}

void myGraph::Dump(CString path)
{
	int i;
	char buf[100];

	try{
		fstream fs(path,ios::out,filebuf::sh_write);      
		fs << "[Nodes]" << endl;
		for( i=0; i<Nodes.GetSize(); i++ )
		{
			sprintf(buf,"%s %f %f %f %f", Nodes[i].lbl,
								Nodes[i].weight,
								Nodes[i].x,
								Nodes[i].y,
								Nodes[i].z);
			fs << buf << endl;
		}
		if(hasdir)
			fs << "[DEdges]" << endl;
		else
			fs << "[Edges]" << endl;
		for( i=0; i<Edges.GetSize(); i++ )
		{
			sprintf(buf,"%s %s %s %f", Edges[i].lbl,
								Edges[i].n0.lbl,
								Edges[i].n1.lbl,
								Edges[i].stress);
			fs << buf << endl;
		}
	}
    catch(CFileException* e){
		throw;
	}
}

void myGraph::paintNode(CDC *dc, LPRECT rect, int i)
{
	int x = (int)(Nodes[i].x);
	int y = (int)(Nodes[i].y);

	TEXTMETRIC Metrics;
	dc->GetTextMetrics(&Metrics);

	int w = strlen(Nodes[i].lbl)*Metrics.tmAveCharWidth + 10;
	int h = Metrics.tmHeight + 4;

	dc->SetTextColor(RGB(255,255,0));
    dc->SetBkColor(RGB(0,Nodes[i].weight*255,125));
	dc->TextOut(rect->left+x-(w-10)/2, rect->bottom-(y+(h-4)/2), Nodes[i].lbl);
}

void myGraph::paintEdge(CDC *dc, LPRECT rect, int i)
{
    double mx, my, l, sx1, sy1, sx2, sy2;
    double alpha, theta;
    
	myEdge e = Edges[i];

	CPen *savePen;
	CPen Pen(PS_SOLID, 1, RGB(e.stress*255, e.stress*255, 255));
	savePen = dc->SelectObject(&Pen);
	dc->SetROP2( R2_COPYPEN );

    int x1 = rect->left+(int)(e.n0.x);
    int y1 = rect->bottom-(int)(e.n0.y);
    int x2 = rect->left+(int)(e.n1.x);
    int y2 = rect->bottom-(int)(e.n1.y);

    if (e.stress > 0.0) 
	{
	  dc->SetTextColor(RGB(125,125,125));
	  dc->SetBkColor(RGB(0,0,0));
	  dc->TextOut(x1+(x2-x1)/2, y1+(y2-y1)/2, e.lbl);
    }

	dc->MoveTo(x1,y1);
	dc->LineTo(x2,y2);

	if(hasdir)
	{
      l = 10;
      alpha = 30 / 180.0 * 3.1415926;
      mx = x1 + 3*(x2-x1) / 4.0 ;
      my = y1 + 3*(y2-y1) / 4.0;

      theta = atan2(y1-y2,x1-x2);
      sx1 = mx + l * cos(theta + alpha);
      sy1 = my + l * sin(theta + alpha);
      sx2 = mx + l * cos(theta - alpha);
      sy2 = my + l * sin(theta - alpha);

      dc->MoveTo(mx, my);
      dc->LineTo(sx1,sy1);

      dc->MoveTo(mx, my);
      dc->LineTo(sx2,sy2);
	}

	dc->SelectObject(savePen);
}
