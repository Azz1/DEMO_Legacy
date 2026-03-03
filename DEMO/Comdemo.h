#ifndef _COMDEMO_H_
#define _COMDEMO_H_

#include <objbase.h>
#include <scode.h>

#undef INTERFACE 
#define INTERFACE IDemo

DECLARE_INTERFACE_(IDemo, IUnknown) 
{
	// *** IUnknown methods ***
	STDMETHOD(QueryInterface)( THIS_ REFIID riid,
								PVOID FAR * ppvObj ) PURE;
	STDMETHOD_(ULONG, AddRef )( THIS ) PURE;
	STDMETHOD_(ULONG, Release)( THIS ) PURE;

	// *** IDemo methods ***
	STDMETHOD(InitEnv  )( THIS_ CWinApp *pcapp, LPSTR name, int subsel, BOOL imode ) PURE;
	STDMETHOD(tParam   )( THIS_ LPRECT prect, int sx, int sy, int ex, int ey ) PURE;
	STDMETHOD(tStatus  )( THIS_ LPRECT prect, int px, int py, char *cx, char *cy ) PURE;
	STDMETHOD(OnShow   )( THIS_ CWnd *pcwnd, CDC *pdc, LPRECT prect ) PURE;
	STDMETHOD(OnSetUp  )( THIS_ ) PURE;
	STDMETHOD(OnSave   )( THIS_ CString name, CArchive &ar ) PURE;
	STDMETHOD(OnLoad   )( THIS_ CString name, CArchive &ar ) PURE;
	STDMETHOD(OnEraseBackground)( THIS_ CDC *dc, LPRECT prect ) PURE;
	// *** IDemo test ***
	STDMETHOD(OnBeep   )( THIS_ UINT uAlert ) PURE;
};

typedef IDemo FAR * LPDEMO;

#endif
