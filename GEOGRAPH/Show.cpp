// Show.CPP

#include <afxwin.h>
#include <afxext.h>
#include <afxtempl.h>
#include <afxdllx.h>
#define INITGUID
#include "Show.h"
#include "Setup.h"
#include "..\srcpool\common.h"

static AFX_EXTENSION_MODULE extensionDLL = {NULL, NULL};

// Module globals 
static ULONG numberDemoObjects = 0;
static DemoClassFactory classFactory;

BOOL   WINAPI   DllMain (HANDLE hInst, 
                        ULONG ul_reason_for_call,
                        LPVOID lpReserved)
{
	AfxInitExtensionModule(extensionDLL, (HINSTANCE)hInst);
	return TRUE;
}

//
// Demo Object Implementation
//

DemoObject::DemoObject()
{
	refCount = 0;
	numberDemoObjects ++; 

	pApp   = NULL;
	pCWnd  = NULL;
	Select = 0;

	first = TRUE;
	// Init PARAMs
	Trace = 0;
	BackGround = 255;
	int i;
	for( i=0; i<5; i ++ )
		oldiParam[i] = iParam[i] = iStep[i] = 0;
	for( i=0; i<10; i++ )
		oldfParam[i] = fParam[i] = fStep[i] = 0.0;
}

DemoObject::~DemoObject()
{
	numberDemoObjects --;
}

STDMETHODIMP DemoObject::QueryInterface(REFIID riid,
									 LPVOID FAR *ppvObj)
{
	if( riid == IID_IUnknown || riid == IID_IDemo )
	{
		*ppvObj = this;
		AddRef();
		return NOERROR;
	}

	*ppvObj = NULL;
	return ResultFromScode( E_NOINTERFACE );
}

STDMETHODIMP_(ULONG) DemoObject::AddRef()
{
	return ++refCount;
}

STDMETHODIMP_(ULONG) DemoObject::Release()
{
	if( --refCount == 0 )
	{
		delete this;
		return 0;
	}
	return refCount;
}

STDMETHODIMP DemoObject::InitEnv( CWinApp *pcapp, LPSTR name, int subsel, BOOL imode )
{
	pApp  = pcapp;
	Name  = name;
	Select = subsel;

	// Init Show Data
	CString citem;
	CString cval;
	citem  = "Trace";
	Trace  = pApp->GetProfileInt(Name, citem, 1);
	citem  = "BackGround";
	BackGround = pApp->GetProfileInt(Name, citem, 255);

	citem  = "IPARAM";
	cval   = pApp->GetProfileString(Name, citem);
	sscanf(cval, "%d %d %d %d %d", 
		   &iParam[0], &iParam[1], &iParam[2], &iParam[3], &iParam[4] );

	citem  = "ISTEP";
	cval   = pApp->GetProfileString(Name, citem);
	sscanf(cval, "%d %d %d %d %d", 
		   &iStep[0], &iStep[1], &iStep[2], &iStep[3], &iStep[4] );
	
	citem  = "FPARAM";
	cval   = pApp->GetProfileString(Name, citem);
	sscanf(cval, "%f %f %f %f %f %f %f %f %f %f", 
		   &fParam[0], &fParam[1], &fParam[2], &fParam[3], &fParam[4],
		   &fParam[5], &fParam[6], &fParam[7], &fParam[8], &fParam[9] );
	
	citem  = "FSTEP";
	cval   = pApp->GetProfileString(Name, citem);
	sscanf(cval, "%f %f %f %f %f %f %f %f %f %f", 
		   &fStep[0], &fStep[1], &fStep[2], &fStep[3], &fStep[4],
		   &fStep[5], &fStep[6], &fStep[7], &fStep[8], &fStep[9] );

	switch( Select )
	{
	case 0:
	case 1:
		if( imode == TRUE )
		{
			CStatusBar *pStatus = (CStatusBar*)pApp->m_pMainWnd->GetDescendantWindow(AFX_IDW_STATUS_BAR);
			CFileDialog dlg( TRUE, "Point Data Files(*.pan)", "*.pan" );
			if( dlg.DoModal() == IDOK )
			{
				fname = dlg.GetPathName();			
				pStatus->SetPaneText( 0, fname );
				pStatus->SendMessage(WM_PAINT);
				frame.ReadData(fname);
				pStatus->SetPaneText( 0, fname );
				pStatus->SendMessage(WM_PAINT);
			}
		}
		break;
	}

	int i;
	for( i = 0; i < 5; i ++ )
		oldiParam[i] = iParam[i];
	for( i = 0; i < 10; i ++ )
		oldfParam[i] = fParam[i];

	return TRUE;
}

void DemoObject::CoordTrans(LPRECT prect, int x, int y, float * cx, float * cy)
{
	float  L, W, CW, CL;

	L = prect->right - prect->left;
	W = prect->bottom - prect->top - 1;
	CL  = fParam[2] - fParam[0];
	CW  = fParam[3] - fParam[1];
	*cx  = fParam[0] + CL * x/L;
	*cy  = fParam[1] + CW * (1.0-y/W);
}

STDMETHODIMP DemoObject::tParam( LPRECT prect, int sx, int sy, int ex, int ey )
{
	if( Trace != 1 ) return FALSE;

	int tmp1, tmp2;
	float csx, csy, cex, cey;

	tmp1 = max( sx, ex );
	tmp2 = min( sx, ex );
	sx   = tmp2;
	ex   = tmp1;
	tmp1 = max( sy, ey );
	tmp2 = min( sy, ey );
	sy   = tmp2;
	ey   = tmp1;

	CoordTrans( prect, sx, ey, &csx, &csy );
	CoordTrans( prect, ex, sy, &cex, &cey );
	fParam[0] = csx;
	fParam[1] = csy;
	fParam[2] = cex;
	fParam[3] = cey;

	return TRUE;
}

STDMETHODIMP DemoObject::tStatus( LPRECT prect, int px, int py, char *cx, char *cy )
{
	int     L, W;
	float   dx, dy;

	L = prect->right - prect->left;
	W = prect->bottom - prect->top;

	switch( Trace )
	{
		case 0:
			return FALSE;
			break;
		case 1:
			CoordTrans( prect, px, py, &dx, &dy );
			sprintf( cx, "X:%.5f", (float)dx );
			sprintf( cy, "Y:%.5f", (float)dy );
			break;
		case 2:
			sprintf( cx, "X:%d", px-L/2 );
			sprintf( cy, "Y:%d", W/2-py );
			break;
	}
	return TRUE;
}

STDMETHODIMP DemoObject::OnShow( CWnd *pcwnd, CDC *pdc, LPRECT prect )
{
	clock_t times, timee;
	pCWnd = pcwnd;
	switch( Select )
	{
		case 0:
			try
			{
				if( first == TRUE )
				{	
					first = FALSE;
					frame.InitMapExt( prect, fParam[0], fParam[1], fParam[2], fParam[3] );
					for( int i = 0; i < 4; i ++ )
						oldfParam[i] = fParam[i];
				}
		
				if( frame.levelno != iParam[1] && iParam[0] )
				{
					Gprintf( pdc->m_hDC, 0, 0, "Initializing contour..." );
					frame.Contour( iParam[1] );
					Gprintf( pdc->m_hDC, 0, 0, NULL );
				}

				return frame.Draw2D( pdc, prect, iParam[0], iParam[1], iParam[2], fParam[0], fParam[1], fParam[2], fParam[3] );
			}
			catch( const char * message )
			{
				AfxMessageBox( message, MB_OK );
			}
			catch( ... )
			{
				AfxMessageBox( "Error occured", MB_OK );
			}			
			break;
		case 1:
			try
			{
				if( frame.levelno != iParam[1] && iParam[0] > 1 )
				{
					Gprintf( pdc->m_hDC, 0, 0, "Initializing contour..." );
					frame.Contour( iParam[1] );
					Gprintf( pdc->m_hDC, 0, 0, NULL );
				}

				if( Init( prect, fParam[0], fParam[1], fParam[2], fParam[3], fParam[4], fParam[5], fParam[6] ) )
				{
					times = clock();
					if( frame.Draw3D( pdc, prect, iParam[0], iParam[2] ) )
					{
						timee = clock();
						Gprintf( pdc->m_hDC, 0, 0, "time: %.2f s", ((float)( timee - times ))/CYCLE );
						return 1;
					}
				}
				else
					Gprintf( pdc->m_hDC, 0, 0, "Invalid 3D project." );
			}
			catch( const char * message )
			{
				AfxMessageBox( message, MB_OK );
			}
			catch( ... )
			{
				AfxMessageBox( "Error occured", MB_OK );
			}
			break;
		default:
			pdc->SetBkColor(RGB(255,255,255));
			pdc->SetTextColor(RGB(0,0,0));
			pdc->TextOut(5,20,"Hello World!");
			break;
	}
	return TRUE;
}

STDMETHODIMP DemoObject::OnShowOther()
{
	CClientDC dc(pCWnd);
	RECT rect;
	pCWnd->GetClientRect(&rect);
	return OnShow(pCWnd, &dc, &rect);
}

STDMETHODIMP DemoObject::OnSetUp()
{
	int iddlg = -1;
	switch( Select )
	{
	case 0:
		iddlg = IDD_MAPSETUP;
		break;
	case 1:
		iddlg = IDD_PANESETUP;
		break;
	}

	if( iddlg == -1 )
		return FALSE;

	HINSTANCE hInstResourceClient = AfxGetResourceHandle();
	AfxSetResourceHandle(extensionDLL.hModule);

	CSetupDialog dlg(iddlg, this );
	dlg.DoModal();
	
	AfxSetResourceHandle(hInstResourceClient);
	return TRUE;
}

STDMETHODIMP DemoObject::OnSave( CString name, CArchive &ar )
{
	ar << name;
	int i;
	for( i = 0; i < 5; i ++ )
		ar << iParam[i];
	for( i = 0; i < 10; i ++ )
		ar << fParam[i];

	ar << fname;
	return TRUE;
}

STDMETHODIMP DemoObject::OnLoad( CString name, CArchive &ar )
{
	int i;
	for( i = 0; i < 5; i ++ )
		ar >> iParam[i];
	for( i = 0; i < 10; i ++ )
		ar >> fParam[i];
	ar >> fname;

	CStatusBar *pStatus = (CStatusBar*)pApp->m_pMainWnd->GetDescendantWindow(AFX_IDW_STATUS_BAR);
	pStatus->SetPaneText( 0, fname );
	pStatus->SendMessage(WM_PAINT);
	frame.ReadData( fname );
	pStatus->SetPaneText( 0, fname );
	pStatus->SendMessage(WM_PAINT);

	for( i = 0; i < 5; i ++ )
		oldiParam[i] = iParam[i];
	for( i = 0; i < 10; i ++ )
		oldfParam[i] = fParam[i];

	return TRUE;
}

STDMETHODIMP DemoObject::OnEraseBackground( CDC *dc, LPRECT prect )
{
	if( BackGround == 255 ) return FALSE;	// Use default 
	
	CBrush   *saveBrush;
	CBrush   brush(RGB(BackGround,BackGround,BackGround));

	saveBrush = dc->SelectObject(&brush );
	dc->FillRect( prect, &brush );
	dc->SelectObject(saveBrush);
	return TRUE;
}

STDMETHODIMP DemoObject::OnBeep( UINT uAlert )
{
	MessageBeep( uAlert );
	return NOERROR;
}

int DemoObject::DumpBitMap(CString& FName, CWnd * pcw)
{
	FILE	       * fp;
	BITMAPFILEHEADER bfHeader;
	BITMAPINFOHEADER biHeader;
	RECT 		 theRect;
	COLORREF	 color;
	BYTE		 r, g, b;
	int 		 len, wid;

	fp = fopen( FName, "wb" );
	if( fp == NULL )
		return -1;

	CClientDC		 dc(pcw);
	SetCursor( LoadCursor( NULL, IDC_WAIT ) );

	pcw->GetClientRect( &theRect );
	len = ( (theRect.right - theRect.left) >> 2 ) << 2;
	wid = theRect.bottom - theRect.top;

	memset( &bfHeader, 0, sizeof(BITMAPFILEHEADER) );
	memset( &biHeader, 0, sizeof(BITMAPINFOHEADER) );

	bfHeader.bfType      = 0x4d42;		/* BM */
	bfHeader.bfSize      = (DWORD)sizeof(BITMAPFILEHEADER) + (DWORD)sizeof(BITMAPINFOHEADER) + (DWORD)len * (DWORD)wid * 3L;
	bfHeader.bfOffBits   = (DWORD)sizeof(BITMAPFILEHEADER) + (DWORD)sizeof(BITMAPINFOHEADER);

	biHeader.biSize          = sizeof(BITMAPINFOHEADER);
	biHeader.biWidth         = len;
	biHeader.biHeight        = wid;
	biHeader.biPlanes        = 1;
	biHeader.biBitCount      = 24;
	biHeader.biCompression   = BI_RGB;
	biHeader.biSizeImage     = (DWORD)len * (DWORD)wid * 3L;

	fwrite( &bfHeader, sizeof(BITMAPFILEHEADER), 1, fp );
	fwrite( &biHeader, sizeof(BITMAPINFOHEADER), 1, fp );

	for( int j = wid-1; j >=0; j -- )
		for( int i = 0; i < len; i ++ )
			{
			color = dc.GetPixel( i, j );
			r     = GetRValue( color );
			g     = GetGValue( color );
			b     = GetBValue( color );
			fputc( b, fp );
			fputc( g, fp );
			fputc( r, fp );
			}

	fclose( fp );

	SetCursor( LoadCursor( NULL, IDC_ARROW ) );
	return 1;
}

//
// IDemo ClassFactory Implementation
//

STDMETHODIMP DemoClassFactory::QueryInterface(REFIID riid,
									 LPVOID FAR *ppvObj)
{
	if( riid == IID_IUnknown || riid == IID_IClassFactory )
	{
		*ppvObj = this;
		AddRef();
		return NOERROR;
	}

	*ppvObj = NULL;
	return ResultFromScode( E_NOINTERFACE );
}

STDMETHODIMP_(ULONG) DemoClassFactory::AddRef()
{
	return ++refCount;
}

STDMETHODIMP_(ULONG) DemoClassFactory::Release()
{
	if( --refCount == 0 )
	{
		return 0;
	}
	return refCount;
}

STDMETHODIMP DemoClassFactory::CreateInstance(
						LPUNKNOWN    pUnkOuter,
						REFIID       riid,
						LPVOID FAR * ppvObject )
{
	// Our object does not support aggregation
	if( pUnkOuter != NULL )
		return ResultFromScode( CLASS_E_NOAGGREGATION );

	// Alloc a new IDemo object
	LPDEMO pDemo = new DemoObject;
	if( pDemo == NULL )
		return ResultFromScode( E_OUTOFMEMORY );

	// Return required interface
	HRESULT hErr = pDemo->QueryInterface( riid, ppvObject );
	if( FAILED( GetScode(hErr) ) )
	{
		delete pDemo;
		return hErr;
	}
	return NOERROR;
}

STDMETHODIMP DemoClassFactory::LockServer( BOOL fLock )
{
	if( fLock )
		numberDemoObjects ++;
	else
		numberDemoObjects --;
	return NOERROR;
}


//
// Support Functions
// DllGetClassObject & DllCanUnloadNow
//

STDAPI DllGetClassObject( REFCLSID rclsid, 
						  REFIID   riid, 
						  LPVOID FAR * ppv )
{
	*ppv = NULL;

	if( rclsid != CLSID_Demo )
		return ResultFromScode( E_FAIL );

	// validate the interface request
	if( riid != IID_IUnknown && riid != IID_IClassFactory )
		return ResultFromScode( E_NOINTERFACE );

	// return a pointer to out static class factory
	*ppv = &classFactory;
	classFactory.AddRef();

	return NOERROR;
}

STDAPI DllCanUnloadNow( void )
{
	if( numberDemoObjects == 0 
		&& classFactory.refCount == 0 )
		return ResultFromScode( S_OK );

	return ResultFromScode( S_FALSE );
}

