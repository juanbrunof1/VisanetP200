SOURCE_DIR=src
OBJ_DIR=obj
OUT_DIR=out
TARGET_FILE=$(APP_NAME)
SDK_LIB_PATH=$(SDK_PATH)\lib
ADK_LIB_PATH=$(ADK_PATH)\lib

CORE_LIB= 	C:\desarrollo\corvet\out\corvet.a
TASKS_LIB = -ltestSO

SDK_LIBS = 	$(SDK_LIB_PATH)\VxSTL.so \
			$(SDK_LIB_PATH)\PED.o \
            $(SDK_LIB_PATH)\VoyNs.o \

EOS_LIBS =	$(EOS_PATH)\lib\CEIF.o \
			$(EOS_PATH)\lib\elog.o \
			$(EOS_PATH)\lib\ssl2.o \
			$(EOS_PATH)\lib\svc_net.o

CTLS_LIB = 	$(CTLS_LIB_PATH)\ctls.o
			
ADK_LIBS=   $(ADK_LIB_PATH)\libposix.so \
			$(ADK_LIB_PATH)\liblog.so \
			$(ADK_LIB_PATH)\libvfiguiprt.so \
			$(ADK_LIB_PATH)\libvfiipc.so \
			$(ADK_LIB_PATH)\libTLV_Util.a \
			$(ADK_LIB_PATH)\libcom.so \
			$(ADK_LIB_PATH)\libsqlite.so \
			$(ADK_LIB_PATH)\libmsr.so \
			$(ADK_LIB_PATH)\libevt.so \
            $(ADK_LIB_PATH)\libEMV_CT_Client.so \
			$(ADK_LIB_PATH)\libEMV_CTLS_Client.so \
			$(ADK_LIB_PATH)\libsec.so \
			$(ADK_LIB_PATH)\libvfisysinfo.so \
			$(ADK_LIB_PATH)\libtec.so \
			$(ADK_LIB_PATH)\libvfisysbar.so \

			
ADK_INCLUDES= -I$(ADK_PATH)\include
CORE_INCLUDES= -IC:\desarrollo\corvet\SRC
			
SOURCES := $(wildcard SRC/*.cpp) $(wildcard SRC/**/*.cpp) 
APP_OBJECTS := $(patsubst %.cpp, %.o, ${SOURCES})
APP_OBJECTSX := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.o, $(notdir ${SOURCES})))

$(OUT_DIR)\$(TARGET_FILE) : $(APP_OBJECTS)
	@echo  Linking...
	@$(LINKER) $(LOPTIONS) $(APP_OBJECTSX) $(SDK_LIBS) $(EOS_LIBS) $(ADK_LIBS) $(CTLS_LIB) $(CORE_LIB) -o $@
	$(SDK_PATH)\bin\vrxhdr -s 900000 -h 0 -lELOG.LIB=N:/ELOG.LIB -lVOYNS.LIB=F:/VOYNS.LIB -lNET.LIB=N:/NET.LIB -lCEIF.LIB=N:/CEIF.LIB -lSSL2.LIB=N:/SSL2.LIB -lCTLS.LIB=N:/CTLS.LIB -lped.lib=T:1/ped.lib $(OUT_DIR)\RefApp.vsa
	
$(APP_OBJECTS) : %.o : %.cpp
	@echo  Compiling $<
	@$(COMPILER) $(COPTIONS) -I$(SDK_INCLUDES) -I$(EOS_INCLUDES) $(ADK_INCLUDES) $(CORE_INCLUDES) -o $(OBJ_DIR)/$(notdir $@) $<
