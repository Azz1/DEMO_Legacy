# Microsoft Developer Studio Generated NMAKE File, Based on beeptest.dsp
!IF "$(CFG)" == ""
CFG=beeptest - Win32 Release
!MESSAGE No configuration specified. Defaulting to beeptest - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "beeptest - Win32 Release" && "$(CFG)" !=\
 "beeptest - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "beeptest.mak" CFG="beeptest - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "beeptest - Win32 Release" (based on\
 "Win32 (x86) Console Application")
!MESSAGE "beeptest - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "beeptest - Win32 Release"

OUTDIR=.
INTDIR=.\test\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\beeptest.exe"

!ELSE 

ALL : "$(OUTDIR)\beeptest.exe"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\beeptest.obj"
	-@erase "$(OUTDIR)\beeptest.exe"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /ML /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE"\
 /Fp"$(INTDIR)\beeptest.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\test\Release/
CPP_SBRS=.
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\beeptest.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:console /incremental:no\
 /pdb:"$(OUTDIR)\beeptest.pdb" /machine:I386 /out:"$(OUTDIR)\beeptest.exe" 
LINK32_OBJS= \
	"$(INTDIR)\beeptest.obj"

"$(OUTDIR)\beeptest.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "beeptest - Win32 Debug"

OUTDIR=.
INTDIR=.\test\Debug
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\beeptest.exe"

!ELSE 

ALL : "$(OUTDIR)\beeptest.exe"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\beeptest.obj"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\beeptest.exe"
	-@erase "$(OUTDIR)\beeptest.ilk"
	-@erase "$(OUTDIR)\beeptest.pdb"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MLd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE"\
 /Fp"$(INTDIR)\beeptest.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\test\Debug/
CPP_SBRS=.
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\beeptest.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:console /incremental:yes\
 /pdb:"$(OUTDIR)\beeptest.pdb" /debug /machine:I386\
 /out:"$(OUTDIR)\beeptest.exe" 
LINK32_OBJS= \
	"$(INTDIR)\beeptest.obj"

"$(OUTDIR)\beeptest.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "beeptest - Win32 Release" || "$(CFG)" ==\
 "beeptest - Win32 Debug"
SOURCE=.\test\beeptest.cpp
DEP_CPP_BEEPT=\
	".\Demo\comdemo.h"\
	

"$(INTDIR)\beeptest.obj" : $(SOURCE) $(DEP_CPP_BEEPT) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)



!ENDIF 

