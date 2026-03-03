# Microsoft Developer Studio Generated NMAKE File, Based on Gwb.dsp
!IF "$(CFG)" == ""
CFG=Gwb - Win32 Release
!MESSAGE No configuration specified. Defaulting to Gwb - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Gwb - Win32 Release" && "$(CFG)" != "Gwb - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Gwb.mak" CFG="Gwb - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Gwb - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Gwb - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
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

!IF  "$(CFG)" == "Gwb - Win32 Release"

OUTDIR=.
INTDIR=.\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Gwb.dll"

!ELSE 

ALL : "$(OUTDIR)\Gwb.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\3d.obj"
	-@erase "$(INTDIR)\Adv.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Euler.obj"
	-@erase "$(INTDIR)\Geo.obj"
	-@erase "$(INTDIR)\Gwb.obj"
	-@erase "$(INTDIR)\gwb.res"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Pane.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Shgwb.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\Split.obj"
	-@erase "$(INTDIR)\Trans.obj"
	-@erase "$(INTDIR)\Undo.obj"
	-@erase "$(OUTDIR)\Gwb.dll"
	-@erase "$(OUTDIR)\Gwb.exp"
	-@erase "$(OUTDIR)\Gwb.lib"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Gwb.pch" /YX /Fo"$(INTDIR)\\"\
 /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\gwb.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Gwb.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:no\
 /pdb:"$(OUTDIR)\Gwb.pdb" /machine:I386 /def:".\gwb.def"\
 /out:"$(OUTDIR)\Gwb.dll" /implib:"$(OUTDIR)\Gwb.lib" 
DEF_FILE= \
	".\gwb.def"
LINK32_OBJS= \
	"$(INTDIR)\3d.obj" \
	"$(INTDIR)\Adv.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Euler.obj" \
	"$(INTDIR)\Geo.obj" \
	"$(INTDIR)\Gwb.obj" \
	"$(INTDIR)\gwb.res" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\Pane.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Shgwb.obj" \
	"$(INTDIR)\Show.obj" \
	"$(INTDIR)\Split.obj" \
	"$(INTDIR)\Trans.obj" \
	"$(INTDIR)\Undo.obj"

"$(OUTDIR)\Gwb.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Gwb - Win32 Debug"

OUTDIR=.\..
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\..\ 
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Gwb.dll"

!ELSE 

ALL : "$(OUTDIR)\Gwb.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\3d.obj"
	-@erase "$(INTDIR)\Adv.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Euler.obj"
	-@erase "$(INTDIR)\Geo.obj"
	-@erase "$(INTDIR)\Gwb.obj"
	-@erase "$(INTDIR)\gwb.res"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Pane.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Shgwb.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\Split.obj"
	-@erase "$(INTDIR)\Trans.obj"
	-@erase "$(INTDIR)\Undo.obj"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\Gwb.dll"
	-@erase "$(OUTDIR)\Gwb.exp"
	-@erase "$(OUTDIR)\Gwb.ilk"
	-@erase "$(OUTDIR)\Gwb.lib"
	-@erase "$(OUTDIR)\Gwb.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Gwb.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\gwb.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Gwb.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:yes\
 /pdb:"$(OUTDIR)\Gwb.pdb" /debug /machine:I386 /def:".\gwb.def"\
 /out:"$(OUTDIR)\Gwb.dll" /implib:"$(OUTDIR)\Gwb.lib" 
DEF_FILE= \
	".\gwb.def"
LINK32_OBJS= \
	"$(INTDIR)\3d.obj" \
	"$(INTDIR)\Adv.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Euler.obj" \
	"$(INTDIR)\Geo.obj" \
	"$(INTDIR)\Gwb.obj" \
	"$(INTDIR)\gwb.res" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\Pane.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Shgwb.obj" \
	"$(INTDIR)\Show.obj" \
	"$(INTDIR)\Split.obj" \
	"$(INTDIR)\Trans.obj" \
	"$(INTDIR)\Undo.obj"

"$(OUTDIR)\Gwb.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "Gwb - Win32 Release" || "$(CFG)" == "Gwb - Win32 Debug"
SOURCE=..\Srcpool\3d.c
DEP_CPP_3D_C0=\
	"..\srcpool\3d.h"\
	"..\srcpool\mat.h"\
	

"$(INTDIR)\3d.obj" : $(SOURCE) $(DEP_CPP_3D_C0) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Adv.c
DEP_CPP_ADV_C=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Adv.obj" : $(SOURCE) $(DEP_CPP_ADV_C) "$(INTDIR)"


SOURCE=..\Srcpool\Common.c
DEP_CPP_COMMO=\
	"..\srcpool\common.h"\
	

"$(INTDIR)\Common.obj" : $(SOURCE) $(DEP_CPP_COMMO) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Euler.c
DEP_CPP_EULER=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Euler.obj" : $(SOURCE) $(DEP_CPP_EULER) "$(INTDIR)"


SOURCE=.\Geo.c
DEP_CPP_GEO_C=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Geo.obj" : $(SOURCE) $(DEP_CPP_GEO_C) "$(INTDIR)"


SOURCE=.\Gwb.c
DEP_CPP_GWB_C=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Gwb.obj" : $(SOURCE) $(DEP_CPP_GWB_C) "$(INTDIR)"


SOURCE=.\gwb.rc

"$(INTDIR)\gwb.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=..\Srcpool\Mat.c
DEP_CPP_MAT_C=\
	"..\srcpool\mat.h"\
	

"$(INTDIR)\Mat.obj" : $(SOURCE) $(DEP_CPP_MAT_C) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Pane.c
DEP_CPP_PANE_=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Pane.obj" : $(SOURCE) $(DEP_CPP_PANE_) "$(INTDIR)"


SOURCE=.\setup.cpp
DEP_CPP_SETUP=\
	"..\Demo\comdemo.h"\
	"..\demo\stdafx.h"\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	".\Setup.h"\
	".\show.h"\
	

"$(INTDIR)\setup.obj" : $(SOURCE) $(DEP_CPP_SETUP) "$(INTDIR)"


SOURCE=.\Shgwb.c
DEP_CPP_SHGWB=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Shgwb.obj" : $(SOURCE) $(DEP_CPP_SHGWB) "$(INTDIR)"


SOURCE=.\Show.cpp
DEP_CPP_SHOW_=\
	"..\Demo\comdemo.h"\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	".\Setup.h"\
	".\show.h"\
	

"$(INTDIR)\Show.obj" : $(SOURCE) $(DEP_CPP_SHOW_) "$(INTDIR)"


SOURCE=.\Split.c
DEP_CPP_SPLIT=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Split.obj" : $(SOURCE) $(DEP_CPP_SPLIT) "$(INTDIR)"


SOURCE=.\Trans.c
DEP_CPP_TRANS=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Trans.obj" : $(SOURCE) $(DEP_CPP_TRANS) "$(INTDIR)"


SOURCE=.\Undo.c
DEP_CPP_UNDO_=\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\gwb.h"\
	".\params.h"\
	

"$(INTDIR)\Undo.obj" : $(SOURCE) $(DEP_CPP_UNDO_) "$(INTDIR)"



!ENDIF 

