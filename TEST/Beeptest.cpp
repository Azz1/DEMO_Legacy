// BEEPTEST.CPP

#include <stdio.h>
#include <afxwin.h>
#include <afxext.h>
#include <afxtempl.h>
#include <ole2ver.h>
#define INITGUID
#include "..\demo\comdemo.h"

DEFINE_GUID(CLSID_Demo,0x5E5A4860,0x3754,0x11D0,0xB2,0x8B,0x44,0x45,0x53,0x54,0x00,0x01);
DEFINE_GUID(IID_IDemo,0x5E5A4861,0x3754,0x11D0,0xB2,0x8B,0x44,0x45,0x53,0x54,0x00,0x01);

BOOL InitCOM()
{
	//Check COM Build Version
	DWORD coVersion = CoBuildVersion();
	if( HIWORD( coVersion ) != rmm || 
		LOWORD( coVersion ) < rup )
	{
		printf( "Bad version of COM!\n" );
		return FALSE;
	}

	// Initialize COM
	HRESULT hErr = CoInitialize( NULL );
	if( FAILED( GetScode(hErr) ) )
	{
		printf( "Failed to initialize OLE!\n" );
		return FALSE;
	}
	return TRUE;
}

void DeinitCOM()
{
	CoUninitialize();
}

void main()
{
	HRESULT hErr;
	LPDEMO  pDemo;
	LPUNKNOWN pUnk;
	LPCLASSFACTORY pCf;

	if( !InitCOM() )
		return;

	printf( "Meyhod 1 ...\n" );
	hErr = CoGetClassObject( 
					   CLSID_Demo,
					   CLSCTX_INPROC,
					   NULL,
					   IID_IClassFactory,
					   (LPVOID FAR *)&pCf );

	long errid = GetScode( hErr );
	if( FAILED( errid ) )
	{
		printf( "failed %lx\n", errid );
	}
	else
	{
		hErr=pCf->CreateInstance( NULL,
					  IID_IDemo,
					  (LPVOID FAR *)&pDemo );
		pCf->Release();

		errid = GetScode( hErr );
		if( FAILED( errid ) )
		{
			printf( "failed inst: %lx\n", errid);
		}
		else
		{
			printf( "OK\n" );
			pDemo->OnBeep(-1);
			pDemo->Release();
		}
	}


	printf( "Meyhod 2 ...\n" );
	hErr = CoCreateInstance( 
					   CLSID_Demo,
					   NULL,
					   CLSCTX_INPROC_SERVER,
					   IID_IUnknown,
					   (LPVOID FAR *)&pUnk );

	errid = GetScode( hErr );
	if( FAILED( errid ) )
	{
		printf( "failed %lx\n", errid );
	}
	else
	{
		pUnk->QueryInterface( IID_IDemo, 
					  (LPVOID FAR *)&pDemo );
		pUnk->Release();
		if( pDemo != NULL )
		{
			printf( "OK\n" );
			pDemo->OnBeep(-1);
			pDemo->Release();
		}
	}
	DeinitCOM();
}