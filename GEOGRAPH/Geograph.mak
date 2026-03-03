# Microsoft Developer Studio Generated NMAKE File, Based on Geograph.dsp
!IF "$(CFG)" == ""
CFG=Geograph - Win32 Release
!MESSAGE No configuration specified. Defaulting to Geograph - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Geograph - Win32 Release" && "$(CFG)" !=\
 "Geograph - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Geograph.mak" CFG="Geograph - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Geograph - Win32 Release" (based on\
 "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Geograph - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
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

!IF  "$(CFG)" == "Geograph - Win32 Release"

OUTDIR=.
INTDIR=.\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Geograph.dll"

!ELSE 

ALL : "$(OUTDIR)\Geograph.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\3d.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Contour.obj"
	-@erase "$(INTDIR)\geograph.res"
	-@erase "$(INTDIR)\Map.obj"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Matrix.obj"
	-@erase "$(INTDIR)\Pane.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(OUTDIR)\Geograph.dll"
	-@erase "$(OUTDIR)\Geograph.exp"
	-@erase "$(OUTDIR)\Geograph.lib"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Geograph.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\geograph.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Geograph.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:no\
 /pdb:"$(OUTDIR)\Geograph.pdb" /machine:I386 /def:".\geograph.def"\
 /out:"$(OUTDIR)\Geograph.dll" /implib:"$(OUTDIR)\Geograph.lib" 
DEF_FILE= \
	".\geograph.def"
LINK32_OBJS= \
	"$(INTDIR)\3d.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Contour.obj" \
	"$(INTDIR)\geograph.res" \
	"$(INTDIR)\Map.obj" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\Matrix.obj" \
	"$(INTDIR)\Pane.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj"

"$(OUTDIR)\Geograph.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Geograph - Win32 Debug"

OUTDIR=.\..
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\..\ 
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Geograph.dll"

!ELSE 

ALL : "$(OUTDIR)\Geograph.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\3d.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Contour.obj"
	-@erase "$(INTDIR)\geograph.res"
	-@erase "$(INTDIR)\Map.obj"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Matrix.obj"
	-@erase "$(INTDIR)\Pane.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\Geograph.dll"
	-@erase "$(OUTDIR)\Geograph.exp"
	-@erase "$(OUTDIR)\Geograph.ilk"
	-@erase "$(OUTDIR)\Geograph.lib"
	-@erase "$(OUTDIR)\Geograph.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Geograph.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\geograph.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Geograph.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:yes\
 /pdb:"$(OUTDIR)\Geograph.pdb" /debug /machine:I386 /def:".\geograph.def"\
 /out:"$(OUTDIR)\Geograph.dll" /implib:"$(OUTDIR)\Geograph.lib" 
DEF_FILE= \
	".\geograph.def"
LINK32_OBJS= \
	"$(INTDIR)\3d.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Contour.obj" \
	"$(INTDIR)\geograph.res" \
	"$(INTDIR)\Map.obj" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\Matrix.obj" \
	"$(INTDIR)\Pane.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj"

"$(OUTDIR)\Geograph.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "Geograph - Win32 Release" || "$(CFG)" ==\
 "Geograph - Win32 Debug"
SOURCE=..\Srcpool\3d.c
DEP_CPP_3D_C0=\
	"..\srcpool\3d.h"\
	"..\srcpool\mat.h"\
	

"$(INTDIR)\3d.obj" : $(SOURCE) $(DEP_CPP_3D_C0) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=..\Srcpool\Common.c
DEP_CPP_COMMO=\
	"..\srcpool\common.h"\
	

"$(INTDIR)\Common.obj" : $(SOURCE) $(DEP_CPP_COMMO) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Contour.cpp
DEP_CPP_CONTO=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\Pane.hpp"\
	

"$(INTDIR)\Contour.obj" : $(SOURCE) $(DEP_CPP_CONTO) "$(INTDIR)"


SOURCE=.\geograph.rc

"$(INTDIR)\geograph.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\Map.cpp
DEP_CPP_MAP_C=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\Pane.hpp"\
	

"$(INTDIR)\Map.obj" : $(SOURCE) $(DEP_CPP_MAP_C) "$(INTDIR)"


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


SOURCE=.\Pane.cpp
DEP_CPP_PANE_=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\Pane.hpp"\
	

"$(INTDIR)\Pane.obj" : $(SOURCE) $(DEP_CPP_PANE_) "$(INTDIR)"


SOURCE=.\setup.cpp
DEP_CPP_SETUP=\
	"..\Demo\comdemo.h"\
	"..\demo\stdafx.h"\
	"..\srcpool\3d.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\Pane.hpp"\
	".\setup.h"\
	".\Show.h"\
	

"$(INTDIR)\setup.obj" : $(SOURCE) $(DEP_CPP_SETUP) "$(INTDIR)"


SOURCE=.\Show.cpp
DEP_CPP_SHOW_=\
	"..\Demo\comdemo.h"\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	"..\srcpool\Matrix.hpp"\
	"..\srcpool\points.hpp"\
	"..\srcpool\Vector.hpp"\
	".\Pane.hpp"\
	".\setup.h"\
	".\Show.h"\
	

"$(INTDIR)\Show.obj" : $(SOURCE) $(DEP_CPP_SHOW_) "$(INTDIR)"



!ENDIF 

