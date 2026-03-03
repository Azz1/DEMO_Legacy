// demoDoc.cpp : implementation of the CDemoDoc class
//

#include "stdafx.h"
#include "demo.h"

#include "demoDoc.h"
#include "CntrItem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDemoDoc

IMPLEMENT_DYNCREATE(CDemoDoc, COleDocument)

BEGIN_MESSAGE_MAP(CDemoDoc, COleDocument)
	//{{AFX_MSG_MAP(CDemoDoc)
	ON_COMMAND(ID_FILE_SAVE, OnFileSave)
	ON_COMMAND(ID_FILE_SAVE_AS, OnFileSaveAs)
	//}}AFX_MSG_MAP
	// Enable default OLE container implementation
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, COleDocument::OnUpdatePasteMenu)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE_LINK, COleDocument::OnUpdatePasteLinkMenu)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_CONVERT, COleDocument::OnUpdateObjectVerbMenu)
	ON_COMMAND(ID_OLE_EDIT_CONVERT, COleDocument::OnEditConvert)
	ON_UPDATE_COMMAND_UI(ID_OLE_EDIT_LINKS, COleDocument::OnUpdateEditLinksMenu)
	ON_COMMAND(ID_OLE_EDIT_LINKS, COleDocument::OnEditLinks)
	ON_UPDATE_COMMAND_UI(ID_OLE_VERB_FIRST, COleDocument::OnUpdateObjectVerbMenu)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CDemoDoc, COleDocument)
	//{{AFX_DISPATCH_MAP(CDemoDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//      DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_IDemo to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {5E5A4862-3754-11D0-B28B-444553540000}
static const IID IID_IDemo =
{ 0x5e5a4862, 0x3754, 0x11d0, { 0xb2, 0x8b, 0x44, 0x45, 0x53, 0x54, 0x0, 0x0 } };

BEGIN_INTERFACE_MAP(CDemoDoc, COleDocument)
	INTERFACE_PART(CDemoDoc, IID_IDemo, Dispatch)
END_INTERFACE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDemoDoc construction/destruction

CDemoDoc::CDemoDoc()
{
	// TODO: add one-time construction code here
	
	pDemo = NULL;
	nSelect = -1;
	EnableAutomation();

	AfxOleLockApp();
}

CDemoDoc::~CDemoDoc()
{
	if( pDemo != NULL )
		pDemo->Release();

	AfxOleUnlockApp();
}

BOOL CDemoDoc::OnNewDocument()
{
	if (!COleDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CDemoDoc serialization

void CDemoDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
		if( pDemo != NULL )
			pDemo->OnSave(GetTitle(), ar);

	} 
	else
	{
		// TODO: add loading code here
		CString name;
		ar >> name;
		for( int i = 0; i < regitms.GetSize(); i ++ )
		{
			if( name.Find(regitms[i].name) == 0 )
			{
				nSelect = i;
				break;
			}
		}
		if( nSelect != -1 )
		{
			CString s = GetTitle();
			CString ns( regitms[nSelect].name );
			ns += s.Right( s.GetLength() - s.ReverseFind('D') );
			SetTitle( ns );
			SetPathName( ns, FALSE );

			if( pDemo != NULL )
				pDemo->Release();
			pDemo = NULL;

			LPUNKNOWN	pUnk;
			HRESULT hErr = CoCreateInstance( 
					   regitms[nSelect].guid,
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
				GUID iid = regitms[nSelect].guid;
				iid.Data1 ++;
				pUnk->QueryInterface( iid, 
					  (LPVOID FAR *)&(pDemo) );
				pUnk->Release();
				if( pDemo != NULL )
				{
					CWinApp *capp = AfxGetApp(); 
					pDemo->InitEnv(capp, regitms[nSelect].name, regitms[nSelect].subsel, FALSE);
					pDemo->OnLoad(GetTitle(), ar);
				}
			}
		} // nSelect != -1
	} // else load

	// Calling the base class COleDocument enables serialization
	//  of the container document's COleClientItem objects.
	// COleDocument::Serialize(ar);
}

/////////////////////////////////////////////////////////////////////////////
// CDemoDoc diagnostics

#ifdef _DEBUG
void CDemoDoc::AssertValid() const
{
	COleDocument::AssertValid();
}

void CDemoDoc::Dump(CDumpContext& dc) const
{
	COleDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CDemoDoc commands

