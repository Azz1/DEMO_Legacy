// demoView.cpp : implementation of the CDemoView class
//

#include "stdafx.h"
#define INITGUID
#include "demo.h"

#include "demoDoc.h"
#include "CntrItem.h"
#include "demoView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDemoView

IMPLEMENT_DYNCREATE(CDemoView, CView)

BEGIN_MESSAGE_MAP(CDemoView, CView)
	//{{AFX_MSG_MAP(CDemoView)
	ON_WM_SETFOCUS()
	ON_WM_SIZE()
	ON_COMMAND(ID_OLE_INSERT_NEW, OnInsertObject)
	ON_COMMAND(ID_CANCEL_EDIT_CNTR, OnCancelEditCntr)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_COMMAND(ID_SETUP, OnSetup)
	ON_WM_ERASEBKGND()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDemoView construction/destruction

CDemoView::CDemoView()
{
	m_pSelection = NULL;
	// TODO: add construction code here
	m_Setup = m_lbdown = m_rbdown = m_CtrDown = Selected = FALSE;
	sx = sy = ex = ey = 0;
}

CDemoView::~CDemoView()
{
}

BOOL CDemoView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

/////////////////////////////////////////////////////////////////////////////
// CDemoView drawing

void CDemoView::OnDraw(CDC* pDC)
{
	CDemoDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	// TODO: add draw code for native data here
	// TODO: also draw all OLE items in the document

	// Draw the selection at an arbitrary position.  This code should be
	//  removed once your real drawing code is implemented.  This position
	//  corresponds exactly to the rectangle returned by CDemoCntrItem,
	//  to give the effect of in-place editing.

	if( pDoc->pDemo != NULL )
	{
		RECT rect;
		GetClientRect( &rect );
		pDoc->pDemo->OnShow(this, pDC, &rect);
	}
}

void CDemoView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	// TODO: remove this code when final selection model code is written
	m_pSelection = NULL;    // initialize selection

}

/////////////////////////////////////////////////////////////////////////////
// OLE Client support and commands

BOOL CDemoView::IsSelected(const CObject* pDocItem) const
{
	// The implementation below is adequate if your selection consists of
	//  only CDemoCntrItem objects.  To handle different selection
	//  mechanisms, the implementation here should be replaced.

	// TODO: implement this function that tests for a selected OLE client item

	return pDocItem == m_pSelection;
}

void CDemoView::OnInsertObject()
{
	// Invoke the standard Insert Object dialog box to obtain information
	//  for new CDemoCntrItem object.
	COleInsertDialog dlg;
	if (dlg.DoModal() != IDOK)
		return;

	BeginWaitCursor();

	CDemoCntrItem* pItem = NULL;
	TRY
	{
		// Create new item connected to this document.
		CDemoDoc* pDoc = GetDocument();
		ASSERT_VALID(pDoc);
		pItem = new CDemoCntrItem(pDoc);
		ASSERT_VALID(pItem);

		// Initialize the item from the dialog data.
		if (!dlg.CreateItem(pItem))
			AfxThrowMemoryException();  // any exception will do
		ASSERT_VALID(pItem);

		// If item created from class list (not from file) then launch
		//  the server to edit the item.
		if (dlg.GetSelectionType() == COleInsertDialog::createNewItem)
			pItem->DoVerb(OLEIVERB_SHOW, this);

		ASSERT_VALID(pItem);

		// As an arbitrary user interface design, this sets the selection
		//  to the last item inserted.

		// TODO: reimplement selection as appropriate for your application

		m_pSelection = pItem;   // set selection to last inserted item
		pDoc->UpdateAllViews(NULL);
	}
	CATCH(CException, e)
	{
		if (pItem != NULL)
		{
			ASSERT_VALID(pItem);
			pItem->Delete();
		}
		AfxMessageBox(IDP_FAILED_TO_CREATE);
	}
	END_CATCH

	EndWaitCursor();
}

// The following command handler provides the standard keyboard
//  user interface to cancel an in-place editing session.  Here,
//  the container (not the server) causes the deactivation.
void CDemoView::OnCancelEditCntr()
{
	// Close any in-place active item on this view.
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL)
	{
		pActiveItem->Close();
	}
	ASSERT(GetDocument()->GetInPlaceActiveItem(this) == NULL);
}

// Special handling of OnSetFocus and OnSize are required for a container
//  when an object is being edited in-place.
void CDemoView::OnSetFocus(CWnd* pOldWnd)
{
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL &&
		pActiveItem->GetItemState() == COleClientItem::activeUIState)
	{
		// need to set focus to this item if it is in the same view
		CWnd* pWnd = pActiveItem->GetInPlaceWindow();
		if (pWnd != NULL)
		{
			pWnd->SetFocus();   // don't call the base class
			return;
		}
	}

	CView::OnSetFocus(pOldWnd);
}

void CDemoView::OnSize(UINT nType, int cx, int cy)
{
	CView::OnSize(nType, cx, cy);
	COleClientItem* pActiveItem = GetDocument()->GetInPlaceActiveItem(this);
	if (pActiveItem != NULL)
		pActiveItem->SetItemRects();
}

/////////////////////////////////////////////////////////////////////////////
// CDemoView diagnostics

#ifdef _DEBUG
void CDemoView::AssertValid() const
{
	CView::AssertValid();
}

void CDemoView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CDemoDoc* CDemoView::GetDocument() // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDemoDoc)));
	return (CDemoDoc*)m_pDocument;
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CDemoView message handlers

void CDemoView::OnMouseMove(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	char   text1[50], text2[50];
	
	CClientDC dc( this );
	RECT rect;
	GetClientRect( &rect );

	CStatusBar * pstatus = (CStatusBar*)
		AfxGetApp()->m_pMainWnd->GetDescendantWindow( AFX_IDW_STATUS_BAR );
	if( pstatus)
	{
		CDemoDoc* pDoc = GetDocument();
		ASSERT_VALID(pDoc);

		BOOL ret = FALSE;
		text1[0] = text2[0] = '\0';
		if( pDoc->pDemo != NULL )
		{	
			ret = pDoc->pDemo->tStatus(&rect, point.x, point.y, text1, text2);
		}
		if(ret == FALSE)
		{
			wsprintf( text1, "X:%d", point.x );
			pstatus -> SetPaneText( 1, text1 );
			wsprintf( text2, "Y:%d", rect.bottom-point.y-1 );
			pstatus -> SetPaneText( 2, text2 );
		}
		else
		{			
			pstatus -> SetPaneText( 1, text1 );
			pstatus -> SetPaneText( 2, text2 );
		}
	}

	if( m_lbdown == TRUE )
	{
		CPen pen( PS_SOLID, 1, RGB(255,255,255) );
		CPen * oldpen = dc.SelectObject( &pen );

		dc.SetROP2( R2_XORPEN );
		DrawRect( &dc );
		ex = point.x;
		ey = point.y;
		DrawRect( &dc );
		dc.SelectObject( oldpen );
	}

	if( m_CtrDown == TRUE )
	{
		CPen pen( PS_SOLID, 1, RGB(255,255,255) );
		CPen * oldpen = dc.SelectObject( &pen );

		dc.SetROP2( R2_XORPEN );
		DrawCross( &dc, &oldpoint );
		DrawCross( &dc, &point );
		dc.SelectObject( oldpen );
	}

	oldpoint = point;

	CView::OnMouseMove(nFlags, point);
}

void CDemoView::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	POINT  pt = point;

	m_lbdown = TRUE;
	SetCapture();
	CClientDC dc( this );
	
	if( Selected == FALSE )
	{
		sx = ex = pt.x;
		sy = ey = pt.y;

		CPen pen( PS_SOLID, 1, RGB(255,255,255) );
		CPen * oldpen = dc.SelectObject( &pen );

		dc.SetROP2( R2_XORPEN );
		DrawRect( &dc );
		dc.SelectObject( oldpen );
	}

	CView::OnLButtonDown(nFlags, point);
}

void CDemoView::OnLButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	m_lbdown = FALSE;
	ReleaseCapture();

	RECT rect;
	GetClientRect( &rect );
	CClientDC dc( this );
	
	if( Selected == FALSE )
		Selected = TRUE;
	else
	{
		if( sx != ex && sy != ey )
		{
			CDemoDoc* pDoc = GetDocument();
			ASSERT_VALID(pDoc);

			if( pDoc->pDemo != NULL )
			{	
				pDoc->pDemo->tParam( &rect, sx, sy, ex, ey );
			}
		}
		Selected = FALSE;
		InvalidateRect(NULL, TRUE);
	}

	CView::OnLButtonUp(nFlags, point);
}

void CDemoView::OnRButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	RECT wrec;

	m_rbdown = TRUE;
	SetCapture();
	
	if( Selected == FALSE )
	{
		GetWindowRect( &wrec );
		pop.TrackPopupMenu( TPM_LEFTALIGN, point.x+wrec.left, point.y+wrec.top, this, NULL );
	}

	CView::OnRButtonDown(nFlags, point);
}

void CDemoView::OnRButtonUp(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default

	m_rbdown = FALSE;
	ReleaseCapture();
	
	CClientDC dc( this );

	if( Selected == TRUE )
	{
		Selected = FALSE;
		CPen pen( PS_SOLID, 1, RGB(255,255,255) );
		CPen * oldpen = dc.SelectObject( &pen );

		dc.SetROP2( R2_XORPEN );
		DrawRect( &dc );
		dc.SelectObject( oldpen );
	}

	CView::OnRButtonUp(nFlags, point);
}


void CDemoView::OnSetup() 
{
	// TODO: Add your command handler code here
	CDemoDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( pDoc->pDemo != NULL )
		pDoc->pDemo->OnSetUp();
}

int CDemoView::DrawRect( CDC * dc )
{
	dc->MoveTo( sx, sy );
	dc->LineTo( ex, sy );
	dc->LineTo( ex, ey );
	dc->LineTo( sx, ey );
	return dc->LineTo( sx, sy );
}

BOOL CDemoView::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	// TODO: Add your specialized code here and/or call the base class

	CDemoDoc* pDoc = GetDocument();
	pDoc->nSelect = LOWORD(wParam) - IDM_ITEMS - 1;
	ASSERT_VALID(pDoc);

	CString s = pDoc->GetTitle();
	CString ns( regitms[pDoc->nSelect].name );
	ns += s.Right( s.GetLength() - s.ReverseFind('D') );
	pDoc->SetTitle( ns );
	pDoc->SetPathName( ns, FALSE );

	if( pDoc->pDemo != NULL )
		pDoc->pDemo->Release();
	pDoc->pDemo = NULL;

	LPUNKNOWN	pUnk;
	HRESULT hErr = CoCreateInstance( 
					   regitms[pDoc->nSelect].guid,
					   NULL,
					   CLSCTX_INPROC_SERVER,
					   IID_IUnknown,
					   (LPVOID FAR *)&pUnk );

	long errid = GetScode( hErr );
	if( FAILED( errid ) )
	{
		char s[100];
		wsprintf( s, "CoCreateInstance:%lx", errid );
		AfxMessageBox(s);
		TRACE( "failed CoCreateInstance!" );
	}
	else
	{
		GUID iid = regitms[pDoc->nSelect].guid;
		iid.Data1 ++;
		pUnk->QueryInterface( iid, 
					  (LPVOID FAR *)&(pDoc->pDemo) );
		pUnk->Release();
		if( pDoc->pDemo != NULL )
		{
			CWinApp *capp = AfxGetApp(); 
			pDoc->pDemo->InitEnv(capp, regitms[pDoc->nSelect].name, regitms[pDoc->nSelect].subsel, TRUE);
			InvalidateRect(NULL, TRUE);
		}
	}
								
	return CView::OnCommand(wParam, lParam);
}

BOOL CDemoView::OnEraseBkgnd(CDC* pDC) 
{
	// TODO: Add your message handler code here and/or call default
	CDemoDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	if( pDoc->pDemo != NULL )
	{
		RECT rect;
		GetClientRect( &rect );
		BOOL r = pDoc->pDemo->OnEraseBackground(pDC, &rect);
		if( r == TRUE )
			return TRUE;
	}

	return CView::OnEraseBkgnd(pDC);
}

void CDemoView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if( nChar == VK_CONTROL && m_CtrDown == FALSE )
	{
		CClientDC dc( this );
		CPen pen( PS_SOLID, 1, RGB(255,255,255) );
		CPen * oldpen = dc.SelectObject( &pen );

		dc.SetROP2( R2_XORPEN );
		DrawCross( &dc, &oldpoint );
		dc.SelectObject( oldpen );
		m_CtrDown = TRUE;
	}

	CView::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CDemoView::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if( nChar == VK_CONTROL && m_CtrDown == TRUE )
	{
		CClientDC dc( this );
		CPen pen( PS_SOLID, 1, RGB(255,255,255) );
		CPen * oldpen = dc.SelectObject( &pen );

		dc.SetROP2( R2_XORPEN );
		DrawCross( &dc, &oldpoint );
		dc.SelectObject( oldpen );
		m_CtrDown = FALSE;
	}
	CView::OnKeyUp(nChar, nRepCnt, nFlags);
}

int CDemoView::DrawCross(CDC *dc, CPoint *p)
{
	RECT rect;
	GetClientRect( &rect );
	dc->MoveTo(0, p->y);
	dc->LineTo(rect.right, p->y);
	dc->MoveTo(p->x, 0);
	dc->LineTo(p->x, rect.bottom);
	return TRUE;
}
