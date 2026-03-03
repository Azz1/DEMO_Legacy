# Microsoft Developer Studio Project File - Name="demo" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=demo - Win32 Release
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "Demo.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Demo.mak" CFG="demo - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "demo - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "demo - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "demo - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir ".\demo\Release"
# PROP BASE Intermediate_Dir ".\demo\Release"
# PROP BASE Target_Dir ".\demo"
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir ""
# PROP Intermediate_Dir ".\demo\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ".\demo"
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /machine:I386 /out:"\zlc\demo\demo.exe"

!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir ".\demo\Debug"
# PROP BASE Intermediate_Dir ".\demo\Debug"
# PROP BASE Target_Dir ".\demo"
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir ""
# PROP Intermediate_Dir ".\demo\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ".\demo"
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 /nologo /subsystem:windows /debug /machine:I386

!ENDIF 

# Begin Target

# Name "demo - Win32 Release"
# Name "demo - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;hpj;bat;for;f90"
# Begin Source File

SOURCE=.\Demo\ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Demo\CntrItem.cpp
# End Source File
# Begin Source File

SOURCE=.\Demo\demo.cpp
# End Source File
# Begin Source File

SOURCE=.\Demo\demo.odl
# End Source File
# Begin Source File

SOURCE=.\Demo\demo.rc
# ADD BASE RSC /l 0x804 /i "Demo"
# ADD RSC /l 0x804 /i "Demo" /i ".\Demo" /i "$(OUTDIR)"
# End Source File
# Begin Source File

SOURCE=.\Demo\demoDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\Demo\demoView.cpp
# End Source File
# Begin Source File

SOURCE=.\Demo\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Demo\ReadMe.txt
# End Source File
# Begin Source File

SOURCE=.\Demo\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl;fi;fd"
# Begin Source File

SOURCE=.\Demo\ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\demo\CntrItem.h
# End Source File
# Begin Source File

SOURCE=.\Demo\demo.h
# End Source File
# Begin Source File

SOURCE=.\Demo\demoDoc.h
# End Source File
# Begin Source File

SOURCE=.\Demo\demoView.h
# End Source File
# Begin Source File

SOURCE=.\Demo\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\demo\stdafx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;cnt;rtf;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\demo\res\demo.ico
# End Source File
# Begin Source File

SOURCE=.\demo\res\demo.rc2
# End Source File
# Begin Source File

SOURCE=.\demo\res\demoDoc.ico
# End Source File
# Begin Source File

SOURCE=.\demo\res\Toolbar.bmp
# End Source File
# End Group
# End Target
# End Project
