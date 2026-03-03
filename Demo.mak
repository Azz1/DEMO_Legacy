# Microsoft Developer Studio Generated NMAKE File, Based on Demo.dsp
!IF "$(CFG)" == ""
CFG=demo - Win32 Release
!MESSAGE No configuration specified. Defaulting to demo - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "demo - Win32 Release" && "$(CFG)" != "demo - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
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
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "demo - Win32 Release"

OUTDIR=.
INTDIR=.\demo\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\demo.exe" "$(OUTDIR)\demo.tlb"

!ELSE 

ALL : "$(OUTDIR)\demo.exe" "$(OUTDIR)\demo.tlb"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\ChildFrm.obj"
	-@erase "$(INTDIR)\CntrItem.obj"
	-@erase "$(INTDIR)\demo.obj"
	-@erase "$(INTDIR)\demo.pch"
	-@erase "$(INTDIR)\demo.res"
	-@erase "$(INTDIR)\demoDoc.obj"
	-@erase "$(INTDIR)\demoView.obj"
	-@erase "$(INTDIR)\MainFrm.obj"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(OUTDIR)\demo.exe"
	-@erase ".\demo.tlb"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\demo.pch" /Yu"stdafx.h" /Fo"$(INTDIR)\\"\
 /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\demo\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\demo.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\demo.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /incremental:no\
 /pdb:"$(OUTDIR)\demo.pdb" /machine:I386 /out:"$(OUTDIR)\demo.exe" 
LINK32_OBJS= \
	"$(INTDIR)\ChildFrm.obj" \
	"$(INTDIR)\CntrItem.obj" \
	"$(INTDIR)\demo.obj" \
	"$(INTDIR)\demo.res" \
	"$(INTDIR)\demoDoc.obj" \
	"$(INTDIR)\demoView.obj" \
	"$(INTDIR)\MainFrm.obj" \
	"$(INTDIR)\StdAfx.obj"

"$(OUTDIR)\demo.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

OUTDIR=.
INTDIR=.\demo\Debug
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\demo.exe" "$(OUTDIR)\demo.tlb" "$(OUTDIR)\demo.bsc"

!ELSE 

ALL : "$(OUTDIR)\demo.exe" "$(OUTDIR)\demo.tlb" "$(OUTDIR)\demo.bsc"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\ChildFrm.obj"
	-@erase "$(INTDIR)\ChildFrm.sbr"
	-@erase "$(INTDIR)\CntrItem.obj"
	-@erase "$(INTDIR)\CntrItem.sbr"
	-@erase "$(INTDIR)\demo.obj"
	-@erase "$(INTDIR)\demo.pch"
	-@erase "$(INTDIR)\demo.res"
	-@erase "$(INTDIR)\demo.sbr"
	-@erase "$(INTDIR)\demoDoc.obj"
	-@erase "$(INTDIR)\demoDoc.sbr"
	-@erase "$(INTDIR)\demoView.obj"
	-@erase "$(INTDIR)\demoView.sbr"
	-@erase "$(INTDIR)\MainFrm.obj"
	-@erase "$(INTDIR)\MainFrm.sbr"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\StdAfx.sbr"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\demo.bsc"
	-@erase "$(OUTDIR)\demo.exe"
	-@erase "$(OUTDIR)\demo.ilk"
	-@erase "$(OUTDIR)\demo.pdb"
	-@erase ".\demo.tlb"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_AFXDLL" /D "_MBCS" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\demo.pch" /Yu"stdafx.h"\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\demo\Debug/
CPP_SBRS=.\demo\Debug/
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\demo.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\demo.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\ChildFrm.sbr" \
	"$(INTDIR)\CntrItem.sbr" \
	"$(INTDIR)\demo.sbr" \
	"$(INTDIR)\demoDoc.sbr" \
	"$(INTDIR)\demoView.sbr" \
	"$(INTDIR)\MainFrm.sbr" \
	"$(INTDIR)\StdAfx.sbr"

"$(OUTDIR)\demo.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=/nologo /subsystem:windows /incremental:yes\
 /pdb:"$(OUTDIR)\demo.pdb" /debug /machine:I386 /out:"$(OUTDIR)\demo.exe" 
LINK32_OBJS= \
	"$(INTDIR)\ChildFrm.obj" \
	"$(INTDIR)\CntrItem.obj" \
	"$(INTDIR)\demo.obj" \
	"$(INTDIR)\demo.res" \
	"$(INTDIR)\demoDoc.obj" \
	"$(INTDIR)\demoView.obj" \
	"$(INTDIR)\MainFrm.obj" \
	"$(INTDIR)\StdAfx.obj"

"$(OUTDIR)\demo.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.c{$(CPP_OBJS)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(CPP_OBJS)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(CPP_OBJS)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(CPP_SBRS)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(CPP_SBRS)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(CPP_SBRS)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<


!IF "$(CFG)" == "demo - Win32 Release" || "$(CFG)" == "demo - Win32 Debug"
SOURCE=.\Demo\ChildFrm.cpp

!IF  "$(CFG)" == "demo - Win32 Release"

DEP_CPP_CHILD=\
	".\Demo\ChildFrm.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	

"$(INTDIR)\ChildFrm.obj" : $(SOURCE) $(DEP_CPP_CHILD) "$(INTDIR)"\
 "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

DEP_CPP_CHILD=\
	".\Demo\ChildFrm.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\demo\stdafx.h"\
	

"$(INTDIR)\ChildFrm.obj"	"$(INTDIR)\ChildFrm.sbr" : $(SOURCE) $(DEP_CPP_CHILD)\
 "$(INTDIR)" "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Demo\CntrItem.cpp

!IF  "$(CFG)" == "demo - Win32 Release"

DEP_CPP_CNTRI=\
	".\demo\CntrItem.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\Demo\demoView.h"\
	

"$(INTDIR)\CntrItem.obj" : $(SOURCE) $(DEP_CPP_CNTRI) "$(INTDIR)"\
 "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

DEP_CPP_CNTRI=\
	".\demo\CntrItem.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\Demo\demoView.h"\
	".\demo\stdafx.h"\
	

"$(INTDIR)\CntrItem.obj"	"$(INTDIR)\CntrItem.sbr" : $(SOURCE) $(DEP_CPP_CNTRI)\
 "$(INTDIR)" "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Demo\demo.cpp

!IF  "$(CFG)" == "demo - Win32 Release"

DEP_CPP_DEMO_=\
	".\Demo\ChildFrm.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\Demo\demoView.h"\
	".\Demo\MainFrm.h"\
	

"$(INTDIR)\demo.obj" : $(SOURCE) $(DEP_CPP_DEMO_) "$(INTDIR)"\
 "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

DEP_CPP_DEMO_=\
	".\Demo\ChildFrm.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\Demo\demoView.h"\
	".\Demo\MainFrm.h"\
	".\demo\stdafx.h"\
	

"$(INTDIR)\demo.obj"	"$(INTDIR)\demo.sbr" : $(SOURCE) $(DEP_CPP_DEMO_)\
 "$(INTDIR)" "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Demo\demo.odl

!IF  "$(CFG)" == "demo - Win32 Release"

MTL_SWITCHES=/nologo /D "NDEBUG" /tlb "$(OUTDIR)\demo.tlb" /mktyplib203 /win32 

"$(OUTDIR)\demo.tlb" : $(SOURCE) "$(OUTDIR)"
	$(MTL) @<<
  $(MTL_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

MTL_SWITCHES=/nologo /D "_DEBUG" /tlb "$(OUTDIR)\demo.tlb" /mktyplib203 /win32 

"$(OUTDIR)\demo.tlb" : $(SOURCE) "$(OUTDIR)"
	$(MTL) @<<
  $(MTL_SWITCHES) $(SOURCE)
<<


!ENDIF 

SOURCE=.\Demo\demo.rc
DEP_RSC_DEMO_R=\
	".\demo\res\demo.ico"\
	".\demo\res\demo.rc2"\
	".\demo\res\demoDoc.ico"\
	".\demo\res\Toolbar.bmp"\
	

!IF  "$(CFG)" == "demo - Win32 Release"


"$(INTDIR)\demo.res" : $(SOURCE) $(DEP_RSC_DEMO_R) "$(INTDIR)"
	$(RSC) /l 0x409 /fo"$(INTDIR)\demo.res" /i ".\Demo" /i "$(OUTDIR)" /i "Demo"\
 /d "NDEBUG" /d "_AFXDLL" $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"


"$(INTDIR)\demo.res" : $(SOURCE) $(DEP_RSC_DEMO_R) "$(INTDIR)"
	$(RSC) /l 0x409 /fo"$(INTDIR)\demo.res" /i ".\Demo" /i "$(OUTDIR)" /i "Demo"\
 /d "_DEBUG" /d "_AFXDLL" $(SOURCE)


!ENDIF 

SOURCE=.\Demo\demoDoc.cpp

!IF  "$(CFG)" == "demo - Win32 Release"

DEP_CPP_DEMOD=\
	".\demo\CntrItem.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	

"$(INTDIR)\demoDoc.obj" : $(SOURCE) $(DEP_CPP_DEMOD) "$(INTDIR)"\
 "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

DEP_CPP_DEMOD=\
	".\demo\CntrItem.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\demo\stdafx.h"\
	

"$(INTDIR)\demoDoc.obj"	"$(INTDIR)\demoDoc.sbr" : $(SOURCE) $(DEP_CPP_DEMOD)\
 "$(INTDIR)" "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Demo\demoView.cpp

!IF  "$(CFG)" == "demo - Win32 Release"

DEP_CPP_DEMOV=\
	".\demo\CntrItem.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\Demo\demoView.h"\
	

"$(INTDIR)\demoView.obj" : $(SOURCE) $(DEP_CPP_DEMOV) "$(INTDIR)"\
 "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

DEP_CPP_DEMOV=\
	".\demo\CntrItem.h"\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\demoDoc.h"\
	".\Demo\demoView.h"\
	".\demo\stdafx.h"\
	

"$(INTDIR)\demoView.obj"	"$(INTDIR)\demoView.sbr" : $(SOURCE) $(DEP_CPP_DEMOV)\
 "$(INTDIR)" "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Demo\MainFrm.cpp

!IF  "$(CFG)" == "demo - Win32 Release"

DEP_CPP_MAINF=\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\MainFrm.h"\
	

"$(INTDIR)\MainFrm.obj" : $(SOURCE) $(DEP_CPP_MAINF) "$(INTDIR)"\
 "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

DEP_CPP_MAINF=\
	".\Demo\comdemo.h"\
	".\Demo\demo.h"\
	".\Demo\MainFrm.h"\
	".\demo\stdafx.h"\
	

"$(INTDIR)\MainFrm.obj"	"$(INTDIR)\MainFrm.sbr" : $(SOURCE) $(DEP_CPP_MAINF)\
 "$(INTDIR)" "$(INTDIR)\demo.pch"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Demo\StdAfx.cpp
DEP_CPP_STDAF=\
	".\demo\stdafx.h"\
	

!IF  "$(CFG)" == "demo - Win32 Release"

CPP_SWITCHES=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\demo.pch" /Yc"stdafx.h" /Fo"$(INTDIR)\\"\
 /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\demo.pch" : $(SOURCE) $(DEP_CPP_STDAF)\
 "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "demo - Win32 Debug"

CPP_SWITCHES=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D\
 "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\demo.pch"\
 /Yc"stdafx.h" /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\StdAfx.obj"	"$(INTDIR)\StdAfx.sbr"	"$(INTDIR)\demo.pch" : $(SOURCE)\
 $(DEP_CPP_STDAF) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ENDIF 


!ENDIF 

