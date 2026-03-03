#ifndef _show_h_
#define _show_h_

#include "..\Demo\comdemo.h"
#include "Pane.hpp"

DEFINE_GUID(CLSID_Demo,0x5E5A4860,0x3754,0x11D0,0xB2,0x8B,0x44,0x45,0x53,0x54,0x00,0x02);
DEFINE_GUID(IID_IDemo,0x5E5A4861,0x3754,0x11D0,0xB2,0x8B,0x44,0x45,0x53,0x54,0x00,0x02);

//
// Demo object Implementation
//

class DemoObject:public IDemo {

private:

	ULONG	refCount;

public:
	int DumpBitMap(CString& FName, CWnd * pcw);

	DemoObject();
	~DemoObject();

	// *** IUnknown methods ***
	STDMETHOD(QueryInterface)( THIS_ REFIID riid,
								PVOID FAR * ppvObj );
	STDMETHOD_(ULONG, AddRef )( THIS );
	STDMETHOD_(ULONG, Release)( THIS );

	// *** IDemo methods ***
	STDMETHOD(InitEnv  )( THIS_ CWinApp *pcapp, LPSTR name, int subsel, BOOL imode );
	STDMETHOD(tParam   )( THIS_ LPRECT prect, int sx, int sy, int ex, int ey );
	STDMETHOD(tStatus  )( THIS_ LPRECT prect, int px, int py, char *cx, char *cy );
	STDMETHOD(OnShow   )( THIS_ CWnd *pcwnd, CDC *pdc, LPRECT prect );
	STDMETHOD(OnSetUp  )( THIS_ );
	STDMETHOD(OnSave   )( THIS_ CString name, CArchive &ar );
	STDMETHOD(OnLoad   )( THIS_ CString name, CArchive &ar );
	STDMETHOD(OnEraseBackground)( THIS_ CDC *dc, LPRECT prect );
	// *** IDemo test ***
	STDMETHOD(OnBeep   )( THIS_ UINT uAlert );

	// *** Local methods ***
	STDMETHOD(OnShowOther)( THIS_ );

	int		Trace, BackGround;

	// PARAMS
	int		iParam[5],  iStep[5];
	float	fParam[10], fStep[10];
	int		oldiParam[5];
	float	oldfParam[10];

	CWnd    *pCWnd;
	CString	 Name;

private:

	CWinApp *pApp;
	int		 Select;
	int		 first;

	CString fname;
	Pane    frame;
	
	void CoordTrans(LPRECT prect, int x, int y, float * cx, float * cy);
};


//
// IDemo ClassFactory Implementation
//

class DemoClassFactory:public IClassFactory {
public:
	ULONG	refCount;

	DemoClassFactory() { refCount = 0; }

	// *** IUnknown methods ***
	STDMETHOD(QueryInterface)( REFIID riid,
								PVOID FAR * ppvObj );
	STDMETHOD_(ULONG, AddRef )();
	STDMETHOD_(ULONG, Release)();

	// *** IClassFactory methods ***
	STDMETHOD(CreateInstance)( LPUNKNOWN    pUnkOuter,
							   REFIID       riid,
							   LPVOID FAR * ppvObject );
	STDMETHOD(LockServer    )( THIS_ BOOL fLock );
};


//
// Support Functions
// DllGetClassObject & DllCanUnloadNow
//

STDAPI DllGetClassObject( REFCLSID rclsid, 
						  REFIID   riid, 
						  LPVOID FAR * ppv );
STDAPI DllCanUnloadNow( void );

#endif
