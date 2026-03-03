# Microsoft Developer Studio Generated NMAKE File, Based on Show.dsp
!IF "$(CFG)" == ""
CFG=Show - Win32 Release
!MESSAGE No configuration specified. Defaulting to Show - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "Show - Win32 Release" && "$(CFG)" != "Show - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "Show.mak" CFG="Show - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "Show - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "Show - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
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

!IF  "$(CFG)" == "Show - Win32 Release"

OUTDIR=.
INTDIR=.\Release
# Begin Custom Macros
OutDir=.
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Show.dll"

!ELSE 

ALL : "$(OUTDIR)\Show.dll"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\3d.obj"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Henon.obj"
	-@erase "$(INTDIR)\Jout.obj"
	-@erase "$(INTDIR)\Julia.obj"
	-@erase "$(INTDIR)\Lorenz.obj"
	-@erase "$(INTDIR)\Lsys.obj"
	-@erase "$(INTDIR)\Mandelbr.obj"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\May.obj"
	-@erase "$(INTDIR)\Newton.obj"
	-@erase "$(INTDIR)\Pfrac.obj"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\Show.res"
	-@erase "$(INTDIR)\Trammel.obj"
	-@erase "$(OUTDIR)\Show.dll"
	-@erase "$(OUTDIR)\Show.exp"
	-@erase "$(OUTDIR)\Show.lib"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_WINDLL" /D "_AFXDLL" /D "_MBCS" /Fp"$(INTDIR)\Show.pch" /YX /Fo"$(INTDIR)\\"\
 /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Release/
CPP_SBRS=.
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Show.res" /d "NDEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Show.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:no\
 /pdb:"$(OUTDIR)\Show.pdb" /machine:I386 /def:".\Show.def"\
 /out:"$(OUTDIR)\Show.dll" /implib:"$(OUTDIR)\Show.lib" 
DEF_FILE= \
	".\Show.def"
LINK32_OBJS= \
	"$(INTDIR)\3d.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Henon.obj" \
	"$(INTDIR)\Jout.obj" \
	"$(INTDIR)\Julia.obj" \
	"$(INTDIR)\Lorenz.obj" \
	"$(INTDIR)\Lsys.obj" \
	"$(INTDIR)\Mandelbr.obj" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\May.obj" \
	"$(INTDIR)\Newton.obj" \
	"$(INTDIR)\Pfrac.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj" \
	"$(INTDIR)\Show.res" \
	"$(INTDIR)\Trammel.obj"

"$(OUTDIR)\Show.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "Show - Win32 Debug"

OUTDIR=.\..
INTDIR=.\Debug
# Begin Custom Macros
OutDir=.\..\ 
# End Custom Macros

!IF "$(RECURSE)" == "0" 

ALL : "$(OUTDIR)\Show.dll" "$(OUTDIR)\Show.bsc"

!ELSE 

ALL : "$(OUTDIR)\Show.dll" "$(OUTDIR)\Show.bsc"

!ENDIF 

CLEAN :
	-@erase "$(INTDIR)\3d.obj"
	-@erase "$(INTDIR)\3d.sbr"
	-@erase "$(INTDIR)\Common.obj"
	-@erase "$(INTDIR)\Common.sbr"
	-@erase "$(INTDIR)\Henon.obj"
	-@erase "$(INTDIR)\Henon.sbr"
	-@erase "$(INTDIR)\Jout.obj"
	-@erase "$(INTDIR)\Jout.sbr"
	-@erase "$(INTDIR)\Julia.obj"
	-@erase "$(INTDIR)\Julia.sbr"
	-@erase "$(INTDIR)\Lorenz.obj"
	-@erase "$(INTDIR)\Lorenz.sbr"
	-@erase "$(INTDIR)\Lsys.obj"
	-@erase "$(INTDIR)\Lsys.sbr"
	-@erase "$(INTDIR)\Mandelbr.obj"
	-@erase "$(INTDIR)\Mandelbr.sbr"
	-@erase "$(INTDIR)\Mat.obj"
	-@erase "$(INTDIR)\Mat.sbr"
	-@erase "$(INTDIR)\May.obj"
	-@erase "$(INTDIR)\May.sbr"
	-@erase "$(INTDIR)\Newton.obj"
	-@erase "$(INTDIR)\Newton.sbr"
	-@erase "$(INTDIR)\Pfrac.obj"
	-@erase "$(INTDIR)\Pfrac.sbr"
	-@erase "$(INTDIR)\setup.obj"
	-@erase "$(INTDIR)\setup.sbr"
	-@erase "$(INTDIR)\Show.obj"
	-@erase "$(INTDIR)\Show.res"
	-@erase "$(INTDIR)\Show.sbr"
	-@erase "$(INTDIR)\Trammel.obj"
	-@erase "$(INTDIR)\Trammel.sbr"
	-@erase "$(INTDIR)\vc50.idb"
	-@erase "$(INTDIR)\vc50.pdb"
	-@erase "$(OUTDIR)\Show.bsc"
	-@erase "$(OUTDIR)\Show.dll"
	-@erase "$(OUTDIR)\Show.exp"
	-@erase "$(OUTDIR)\Show.ilk"
	-@erase "$(OUTDIR)\Show.lib"
	-@erase "$(OUTDIR)\Show.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

"$(INTDIR)" :
    if not exist "$(INTDIR)/$(NULL)" mkdir "$(INTDIR)"

CPP_PROJ=/nologo /MDd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_WINDLL" /D "_AFXDLL" /D "_MBCS" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\Show.pch"\
 /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.\Debug/
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC_PROJ=/l 0x409 /fo"$(INTDIR)\Show.res" /d "_DEBUG" /d "_AFXDLL" 
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\Show.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\3d.sbr" \
	"$(INTDIR)\Common.sbr" \
	"$(INTDIR)\Henon.sbr" \
	"$(INTDIR)\Jout.sbr" \
	"$(INTDIR)\Julia.sbr" \
	"$(INTDIR)\Lorenz.sbr" \
	"$(INTDIR)\Lsys.sbr" \
	"$(INTDIR)\Mandelbr.sbr" \
	"$(INTDIR)\Mat.sbr" \
	"$(INTDIR)\May.sbr" \
	"$(INTDIR)\Newton.sbr" \
	"$(INTDIR)\Pfrac.sbr" \
	"$(INTDIR)\setup.sbr" \
	"$(INTDIR)\Show.sbr" \
	"$(INTDIR)\Trammel.sbr"

"$(OUTDIR)\Show.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=uuid.lib /nologo /subsystem:windows /dll /incremental:yes\
 /pdb:"$(OUTDIR)\Show.pdb" /debug /machine:I386 /def:".\Show.def"\
 /out:"$(OUTDIR)\Show.dll" /implib:"$(OUTDIR)\Show.lib" 
DEF_FILE= \
	".\Show.def"
LINK32_OBJS= \
	"$(INTDIR)\3d.obj" \
	"$(INTDIR)\Common.obj" \
	"$(INTDIR)\Henon.obj" \
	"$(INTDIR)\Jout.obj" \
	"$(INTDIR)\Julia.obj" \
	"$(INTDIR)\Lorenz.obj" \
	"$(INTDIR)\Lsys.obj" \
	"$(INTDIR)\Mandelbr.obj" \
	"$(INTDIR)\Mat.obj" \
	"$(INTDIR)\May.obj" \
	"$(INTDIR)\Newton.obj" \
	"$(INTDIR)\Pfrac.obj" \
	"$(INTDIR)\setup.obj" \
	"$(INTDIR)\Show.obj" \
	"$(INTDIR)\Show.res" \
	"$(INTDIR)\Trammel.obj"

"$(OUTDIR)\Show.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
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


!IF "$(CFG)" == "Show - Win32 Release" || "$(CFG)" == "Show - Win32 Debug"
SOURCE=..\Srcpool\3d.c
DEP_CPP_3D_C0=\
	"..\srcpool\3d.h"\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\3d.obj" : $(SOURCE) $(DEP_CPP_3D_C0) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\3d.obj"	"$(INTDIR)\3d.sbr" : $(SOURCE) $(DEP_CPP_3D_C0) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=..\Srcpool\Common.c
DEP_CPP_COMMO=\
	"..\srcpool\common.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Common.obj" : $(SOURCE) $(DEP_CPP_COMMO) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Common.obj"	"$(INTDIR)\Common.sbr" : $(SOURCE) $(DEP_CPP_COMMO)\
 "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\Henon.c
DEP_CPP_HENON=\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Henon.obj" : $(SOURCE) $(DEP_CPP_HENON) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Henon.obj"	"$(INTDIR)\Henon.sbr" : $(SOURCE) $(DEP_CPP_HENON)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Jout.c
DEP_CPP_JOUT_=\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Jout.obj" : $(SOURCE) $(DEP_CPP_JOUT_) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Jout.obj"	"$(INTDIR)\Jout.sbr" : $(SOURCE) $(DEP_CPP_JOUT_)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Julia.c
DEP_CPP_JULIA=\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Julia.obj" : $(SOURCE) $(DEP_CPP_JULIA) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Julia.obj"	"$(INTDIR)\Julia.sbr" : $(SOURCE) $(DEP_CPP_JULIA)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Lorenz.c
DEP_CPP_LOREN=\
	"..\srcpool\3d.h"\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Lorenz.obj" : $(SOURCE) $(DEP_CPP_LOREN) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Lorenz.obj"	"$(INTDIR)\Lorenz.sbr" : $(SOURCE) $(DEP_CPP_LOREN)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Lsys.c

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Lsys.obj" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Lsys.obj"	"$(INTDIR)\Lsys.sbr" : $(SOURCE) "$(INTDIR)"


!ENDIF 

SOURCE=.\Mandelbr.c
DEP_CPP_MANDE=\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Mandelbr.obj" : $(SOURCE) $(DEP_CPP_MANDE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Mandelbr.obj"	"$(INTDIR)\Mandelbr.sbr" : $(SOURCE) $(DEP_CPP_MANDE)\
 "$(INTDIR)"


!ENDIF 

SOURCE=..\Srcpool\Mat.c
DEP_CPP_MAT_C=\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Mat.obj" : $(SOURCE) $(DEP_CPP_MAT_C) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Mat.obj"	"$(INTDIR)\Mat.sbr" : $(SOURCE) $(DEP_CPP_MAT_C)\
 "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


!ENDIF 

SOURCE=.\May.c

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\May.obj" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\May.obj"	"$(INTDIR)\May.sbr" : $(SOURCE) "$(INTDIR)"


!ENDIF 

SOURCE=.\Newton.c
DEP_CPP_NEWTO=\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Newton.obj" : $(SOURCE) $(DEP_CPP_NEWTO) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Newton.obj"	"$(INTDIR)\Newton.sbr" : $(SOURCE) $(DEP_CPP_NEWTO)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Pfrac.c

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Pfrac.obj" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Pfrac.obj"	"$(INTDIR)\Pfrac.sbr" : $(SOURCE) "$(INTDIR)"


!ENDIF 

SOURCE=.\setup.cpp
DEP_CPP_SETUP=\
	"..\Demo\comdemo.h"\
	"..\demo\stdafx.h"\
	".\setup.h"\
	".\Show.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\setup.obj" : $(SOURCE) $(DEP_CPP_SETUP) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\setup.obj"	"$(INTDIR)\setup.sbr" : $(SOURCE) $(DEP_CPP_SETUP)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Show.cpp
DEP_CPP_SHOW_=\
	"..\Demo\comdemo.h"\
	"..\srcpool\3d.h"\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	".\setup.h"\
	".\Show.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Show.obj" : $(SOURCE) $(DEP_CPP_SHOW_) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Show.obj"	"$(INTDIR)\Show.sbr" : $(SOURCE) $(DEP_CPP_SHOW_)\
 "$(INTDIR)"


!ENDIF 

SOURCE=.\Show.rc

"$(INTDIR)\Show.res" : $(SOURCE) "$(INTDIR)"
	$(RSC) $(RSC_PROJ) $(SOURCE)


SOURCE=.\Trammel.c
DEP_CPP_TRAMM=\
	"..\srcpool\common.h"\
	"..\srcpool\mat.h"\
	

!IF  "$(CFG)" == "Show - Win32 Release"


"$(INTDIR)\Trammel.obj" : $(SOURCE) $(DEP_CPP_TRAMM) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "Show - Win32 Debug"


"$(INTDIR)\Trammel.obj"	"$(INTDIR)\Trammel.sbr" : $(SOURCE) $(DEP_CPP_TRAMM)\
 "$(INTDIR)"


!ENDIF 


!ENDIF 

