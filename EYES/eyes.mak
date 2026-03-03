# Microsoft Developer Studio Generated NMAKE File, Based on eyes.dsp
!IF "$(CFG)" == ""
CFG=eyes - Win32 Release
!MESSAGE No configuration specified. Defaulting to eyes - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "eyes - Win32 Release" && "$(CFG)" != "eyes - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "eyes.mak" CFG="eyes - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "eyes - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "eyes - Win32 Debug" (based on "Win32 (x86) Application")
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

!IF  "$(CFG)" == "eyes - Win32 Release"

OUTDIR=.
INTDIR=.\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\eyes.exe"

!ELSE 

ALL : "$(OUTDIR)\eyes.exe"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\Eyes.obj"
	-@erase "$(INTDIR)\Eyes.res"
	-@erase "$(INTDIR)\Eyesmain.obj"
	-@erase "$(OUTDIR)\eyes.exe"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /ML /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)\eyes.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Eyes.res" /d "NDEBUG" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\eyes.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:no\
 /pdb:"$(OUTDIR)\eyes.pdb" /machine:I386 /out:"$(OUTDIR)\eyes.exe" 
LINK32_OBJS= \
	"$(INTDIR)\Eyes.obj" \
	"$(INTDIR)\Eyes.res" \
	"$(INTDIR)\Eyesmain.obj"

"$(OUTDIR)\eyes.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "eyes - Win32 Debug"

OUTDIR=.\..
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\..\ 
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\eyes.exe"

!ELSE 

ALL : "$(OUTDIR)\eyes.exe"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\Eyes.obj"
	-@erase "$(INTDIR)\Eyes.res"
	-@erase "$(INTDIR)\Eyesmain.obj"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\eyes.exe"
	-@erase "$(OUTDIR)\eyes.ilk"
	-@erase "$(OUTDIR)\eyes.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MLd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /Fp"$(INTDIR)\eyes.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Eyes.res" /d "_DEBUG" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\eyes.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:windows /incremental:yes\
 /pdb:"$(OUTDIR)\eyes.pdb" /debug /machine:I386 /out:"$(OUTDIR)\eyes.exe" 
LINK32_OBJS= \
	"$(INTDIR)\Eyes.obj" \
	"$(INTDIR)\Eyes.res" \
	"$(INTDIR)\Eyesmain.obj"

"$(OUTDIR)\eyes.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "eyes - Win32 Release" || "$(CFG)" == "eyes - Win32 Debug"
SOURCE=.\Eyes.cpp
DEP_CPP_EYES_=\
	".\Eyes.h"\
	".\Eyes.hpp"\
	

"$(INTDIR)\Eyes.obj" : $(SOURCE) $(DEP_CPP_EYES_) "$(INTDIR)"


SOURCE=.\Eyes.rc
DEP_RSC_EYES_R=\
	".\DEMO.ICO"\
	".\Eyes.h"\
	

"$(INTDIR)\Eyes.res" : $(SOURCE) $(DEP_RSC_EYES_R) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\Eyesmain.cpp
DEP_CPP_EYESM=\
	".\Eyes.h"\
	".\Eyes.hpp"\
	

"$(INTDIR)\Eyesmain.obj" : $(SOURCE) $(DEP_CPP_EYESM) "$(INTDIR)"



!ENDIF 

