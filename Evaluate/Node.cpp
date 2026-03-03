// Node.cpp: implementation of the Node class.
//
//////////////////////////////////////////////////////////////////////

#include "Node.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

myNode::myNode()
{
  weight = 0.0;
  x = y = z = 0.0;
}

myNode::myNode(CString l)
{
  lbl = l;
  weight = 0.0;
  x = y = z = 0.0;
}

myNode::~myNode()
{

}

bool myNode::operator ==(const myNode &n)
{
  if(lbl == n.lbl) return true;
  return false;
}
