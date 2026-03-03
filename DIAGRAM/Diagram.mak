# Microsoft Developer Studio Generated NMAKE File, Based on Diagram.dsp
!IF "$(CFG)" == ""
CFG=Diagram - Win32 Release
!MESSAGE No configuration specified. Defaulting to Diagram - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Diagram - Win32 Release" && "$(CFG)" !=\
 "Diagram - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Diagram.mak" CFG="Diagram - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Diagram - Win32 Release" (based on\
 "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Diagram - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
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

!IF  "$(CFG)" == "Diagram - Win32 Release"

OUTDIR=.
INTDIR=.\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Diagram.dll"

!ELSE 

ALL : "$(OUTDIR)\Diagram.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Diagram.obj"
	-@erase "$(INTDIR)\diagram.res"
	-@erase "$(INTDIR)\Fcurve.obj"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Matrix.obj"
	-@erase "$(INTDIR)\Scurve.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(OUTDIR)\Diagram.dll"
	-@erase "$(OUTDIR)\Diagram.exp"
	-@erase "$(OUTDIR)\Diagram.lib"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Diagram.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\diagram.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Diagram.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:no\
 /pdb:"$(OUTDIR)\Diagram.pdb" /machine:I386 /def:".\diagram.def"\
 /out:"$(OUTDIR)\Diagram.dll" /implib:"$(OUTDIR)\Diagram.lib" 
DEF_FILE= \
	".\diagram.def"
LINK32_OBJS= \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Diagram.obj" \
	"$(INTDIR)\diagram.res" \
	"$(INTDIR)\Fcurve.obj" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\Matrix.obj" \
	"$(INTDIR)\Scurve.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj"

"$(OUTDIR)\Diagram.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Diagram - Win32 Debug"

OUTDIR=.\..
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\..\ 
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Diagram.dll"

!ELSE 

ALL : "$(OUTDIR)\Diagram.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Diagram.obj"
	-@erase "$(INTDIR)\diagram.res"
	-@erase "$(INTDIR)\Fcurve.obj"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Matrix.obj"
	-@erase "$(INTDIR)\Scurve.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\Diagram.dll"
	-@erase "$(OUTDIR)\Diagram.exp"
	-@erase "$(OUTDIR)\Diagram.ilk"
	-@erase "$(OUTDIR)\Diagram.lib"
	-@erase "$(OUTDIR)\Diagram.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Diagram.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\diagram.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Diagram.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:yes\
 /pdb:"$(OUTDIR)\Diagram.pdb" /debug /machine:I386 /def:".\diagram.def"\
 /out:"$(OUTDIR)\Diagram.dll" /implib:"$(OUTDIR)\Diagram.lib" 
DEF_FILE= \
	".\diagram.def"
LINK32_OBJS= \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Diagram.obj" \
	"$(INTDIR)\diagram.res" \
	"$(INTDIR)\Fcurve.obj" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\Matrix.obj" \
	"$(INTDIR)\Scurve.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj"

"$(OUTDIR)\Diagram.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "Diagram - Win32 Release" || "$(CFG)" ==\
 "Diagram - Win32 Debug"
SOURCE=..\Srcpool\Common.c
DEP_CPP_COMMO=\
	"..\srcpool\common.h"\
	

"$(INTDIR)\Common.obj" : $(SOURCE) $(DEP_CPP_COMMO) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Diagram.cpp
DEP_CPP_DIAGR=\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\diagram.hpp"\
	

"$(INTDIR)\Diagram.obj" : $(SOURCE) $(DEP_CPP_DIAGR) "$(INTDIR)"


SOURCE=.\diagram.RC

"$(INTDIR)\diagram.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\Fcurve.cpp
DEP_CPP_FCURV=\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\diagram.hpp"\
	

"$(INTDIR)\Fcurve.obj" : $(SOURCE) $(DEP_CPP_FCURV) "$(INTDIR)"


SOURCE=..\Srcpool\Mat.c
DEP_CPP_MAT_C=\
	"..\srcpool\mat.h"\
	

"$(INTDIR)\Mat.obj" : $(SOURCE) $(DEP_CPP_MAT_C) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=..\Srcpool\Matrix.cpp
DEP_CPP_MATRI=\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\Vector.hpp"\
	

"$(INTDIR)\Matrix.obj" : $(SOURCE) $(DEP_CPP_MATRI) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Scurve.cpp
DEP_CPP_SCURV=\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\diagram.hpp"\
	

"$(INTDIR)\Scurve.obj" : $(SOURCE) $(DEP_CPP_SCURV) "$(INTDIR)"


SOURCE=.\setup.cpp
DEP_CPP_SETUP=\
	"..\Demo\comdemo.h"\
	"..\demo\stdafx.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\diagram.hpp"\
	".\Setup.h"\
	".\Show.h"\
	

"$(INTDIR)\setup.obj" : $(SOURCE) $(DEP_CPP_SETUP) "$(INTDIR)"


SOURCE=.\Show.cpp
DEP_CPP_SHOW_=\
	"..\Demo\comdemo.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\diagram.hpp"\
	".\Setup.h"\
	".\Show.h"\
	

"$(INTDIR)\Show.obj" : $(SOURCE) $(DEP_CPP_SHOW_) "$(INTDIR)"



!ENDIF 

