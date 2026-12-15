###############################################################################
#####               This makefile generates MSTALC2.DLL                   #####
###############################################################################
!include $(WGDEV)\src\gcrules.mak

VIRDIR = .\GCVIRDAT

DLLLIB =            \
     $(DLLLIB)      \
     wgserver.lib   \
     galgsbl.lib

VIRFILES =          \
     GCVIRDAT\MSTALC2.VIR  \
     GCVIRDAT\MSTALC2U.VIR 

PARSEOPTS = $(PARSEOPTS) -DIS30

DEFILE =

!if $(OS) == WG2
DLLLIB = $(DLLLIB) $(BORLAND)\lib\mathh.lib ${DOSEXT}\bc4\lib\phapi.lib
MATHDLL = $(DOSEXT)\bc4\lib\fpdmy
DEFILE = $(WGLIBDIR)\mathdef.def
!endif

OBJFILES =          \
     ${TEMPDIR}\alc2.obj       \
     ${TEMPDIR}\alc2alc.obj    \
     ${TEMPDIR}\alc2cmd.obj    \
     ${TEMPDIR}\alc2com.obj    \
     ${TEMPDIR}\alc2obr.obj    \
     ${TEMPDIR}\alc2pot.obj    \
     ${TEMPDIR}\alc2rom.obj    \
     ${TEMPDIR}\alc2rsf.obj    \
     ${TEMPDIR}\alc2tim.obj    \
     ${TEMPDIR}\alc2utl.obj    \
     ${TEMPDIR}\gamutils.obj   

mstalc2.dll:        \
     $(GCBUILD)     \
     $(OBJFILES)    \
     $(DLLLIB)      \
     $(DEFILE)      \
     $(VIRFILES)
     $(LINK) $(LIBCMD) @&&|
$(PRODLL) ${MATHDLL} $(OBJFILES)
$(RUNDIR)\$&
$(RUNDIR)\$&
$(DLLLIB) $(LINKDLL)
$(DEFILE)
|
