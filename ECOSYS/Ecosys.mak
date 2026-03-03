# Microsoft Developer Studio Generated NMAKE File, Based on Ecosys.dsp
!IF "$(CFG)" == ""
CFG=Ecosys - Win32 Release
!MESSAGE No configuration specified. Defaulting to Ecosys - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Ecosys - Win32 Release" && "$(CFG)" != "Ecosys - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Ecosys.mak" CFG="Ecosys - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Ecosys - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Ecosys - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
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

!IF  "$(CFG)" == "Ecosys - Win32 Release"

OUTDIR=.
INTDIR=.\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Ecosys.dll"

!ELSE 

ALL : "$(OUTDIR)\Ecosys.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\Bitset.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Containr.obj"
	-@erase "$(INTDIR)\Creature.obj"
	-@erase "$(INTDIR)\Dbllist.obj"
	-@erase "$(INTDIR)\Ecosys.obj"
	-@erase "$(INTDIR)\ecosys.res"
	-@erase "$(INTDIR)\Grazer.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\Worklist.obj"
	-@erase "$(OUTDIR)\Ecosys.dll"
	-@erase "$(OUTDIR)\Ecosys.exp"
	-@erase "$(OUTDIR)\Ecosys.lib"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Ecosys.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\ecosys.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Ecosys.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:no\
 /pdb:"$(OUTDIR)\Ecosys.pdb" /machine:I386 /def:".\ecosys.def"\
 /out:"$(OUTDIR)\Ecosys.dll" /implib:"$(OUTDIR)\Ecosys.lib" 
DEF_FILE= \
	".\ecosys.def"
LINK32_OBJS= \
	"$(INTDIR)\Bitset.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Containr.obj" \
	"$(INTDIR)\Creature.obj" \
	"$(INTDIR)\Dbllist.obj" \
	"$(INTDIR)\Ecosys.obj" \
	"$(INTDIR)\ecosys.res" \
	"$(INTDIR)\Grazer.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj" \
	"$(INTDIR)\Worklist.obj"

"$(OUTDIR)\Ecosys.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Ecosys - Win32 Debug"

OUTDIR=.\..
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\..\ 
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Ecosys.dll"

!ELSE 

ALL : "$(OUTDIR)\Ecosys.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\Bitset.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Containr.obj"
	-@erase "$(INTDIR)\Creature.obj"
	-@erase "$(INTDIR)\Dbllist.obj"
	-@erase "$(INTDIR)\Ecosys.obj"
	-@erase "$(INTDIR)\ecosys.res"
	-@erase "$(INTDIR)\Grazer.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(INTDIR)\Worklist.obj"
	-@erase "$(OUTDIR)\Ecosys.dll"
	-@erase "$(OUTDIR)\Ecosys.exp"
	-@erase "$(OUTDIR)\Ecosys.ilk"
	-@erase "$(OUTDIR)\Ecosys.lib"
	-@erase "$(OUTDIR)\Ecosys.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Ecosys.pch" /YX\
 /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\ecosys.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Ecosys.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:yes\
 /pdb:"$(OUTDIR)\Ecosys.pdb" /debug /machine:I386 /def:".\ecosys.def"\
 /out:"$(OUTDIR)\Ecosys.dll" /implib:"$(OUTDIR)\Ecosys.lib" 
DEF_FILE= \
	".\ecosys.def"
LINK32_OBJS= \
	"$(INTDIR)\Bitset.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Containr.obj" \
	"$(INTDIR)\Creature.obj" \
	"$(INTDIR)\Dbllist.obj" \
	"$(INTDIR)\Ecosys.obj" \
	"$(INTDIR)\ecosys.res" \
	"$(INTDIR)\Grazer.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj" \
	"$(INTDIR)\Worklist.obj"

"$(OUTDIR)\Ecosys.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "Ecosys - Win32 Release" || "$(CFG)" == "Ecosys - Win32 Debug"
SOURCE=.\Bitset.cpp
DEP_CPP_BITSE=\
	".\BitSet.hpp"\
	

"$(INTDIR)\Bitset.obj" : $(SOURCE) $(DEP_CPP_BITSE) "$(INTDIR)"


SOURCE=..\Srcpool\Common.c
DEP_CPP_COMMO=\
	"..\srcpool\common.h"\
	

"$(INTDIR)\Common.obj" : $(SOURCE) $(DEP_CPP_COMMO) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\Containr.cpp
DEP_CPP_CONTA=\
	".\Containr.hpp"\
	

"$(INTDIR)\Containr.obj" : $(SOURCE) $(DEP_CPP_CONTA) "$(INTDIR)"


SOURCE=.\Creature.cpp
DEP_CPP_CREAT=\
	".\Containr.hpp"\
	".\Creature.hpp"\
	".\DblList.hpp"\
	".\WorkList.hpp"\
	

"$(INTDIR)\Creature.obj" : $(SOURCE) $(DEP_CPP_CREAT) "$(INTDIR)"


SOURCE=.\Dbllist.cpp
DEP_CPP_DBLLI=\
	".\Containr.hpp"\
	".\DblList.hpp"\
	

"$(INTDIR)\Dbllist.obj" : $(SOURCE) $(DEP_CPP_DBLLI) "$(INTDIR)"


SOURCE=.\Ecosys.cpp
DEP_CPP_ECOSY=\
	"..\srcpool\common.h"\
	".\BitGrid.hpp"\
	".\BitSet.hpp"\
	".\Containr.hpp"\
	".\Creature.hpp"\
	".\DblList.hpp"\
	".\Grazer.hpp"\
	".\WorkList.hpp"\
	

"$(INTDIR)\Ecosys.obj" : $(SOURCE) $(DEP_CPP_ECOSY) "$(INTDIR)"


SOURCE=.\ecosys.rc

"$(INTDIR)\ecosys.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\Grazer.cpp
DEP_CPP_GRAZE=\
	".\BitGrid.hpp"\
	".\BitSet.hpp"\
	".\Containr.hpp"\
	".\Creature.hpp"\
	".\DblList.hpp"\
	".\Grazer.hpp"\
	".\WorkList.hpp"\
	

"$(INTDIR)\Grazer.obj" : $(SOURCE) $(DEP_CPP_GRAZE) "$(INTDIR)"


SOURCE=.\setup.cpp
DEP_CPP_SETUP=\
	"..\Demo\comdemo.h"\
	"..\demo\stdafx.h"\
	".\setup.h"\
	".\Show.h"\
	

"$(INTDIR)\setup.obj" : $(SOURCE) $(DEP_CPP_SETUP) "$(INTDIR)"


SOURCE=.\Show.cpp
DEP_CPP_SHOW_=\
	"..\Demo\comdemo.h"\
	"..\srcpool\common.h"\
	".\setup.h"\
	".\Show.h"\
	

"$(INTDIR)\Show.obj" : $(SOURCE) $(DEP_CPP_SHOW_) "$(INTDIR)"


SOURCE=.\Worklist.cpp
DEP_CPP_WORKL=\
	".\Containr.hpp"\
	".\DblList.hpp"\
	".\WorkList.hpp"\
	

"$(INTDIR)\Worklist.obj" : $(SOURCE) $(DEP_CPP_WORKL) "$(INTDIR)"



!ENDIF 

