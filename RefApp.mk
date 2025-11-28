SOURCE_DIR=src
OBJ_DIR=obj
OUT_DIR=out
TARGET_FILE=$(APP_NAME)
CORE_LIB_PATH=C:\VDE\workspace\adc-lac-corebasedapps-visanet-mx\core\out
ADK_LIB_PATH=$(ADK_PATH)\lib

CORE_LIB= 	corvet.a
TASKS_LIB = -ltestSO

SDK_LIBS=	-lvfiplatforminfo \
			-lsvc_utility \
			-lvfibuzzer \
			-lsvc_powermngt \
			-lsvc_led \
			-lsvc_net \
			-lsvc_mplayer \
			-lsvc_kbd \
			-lsvc_sound \
			-lsvc_sysinfo \
			-lpng

ADK_LIBS= 	-lrt \
			-llog \
			-lvfiguiprt \
			-lvfiipc \
			-lTLV_Util \
			-lpthread \
			-lvfiplatforminfo \
			-lsvc_utility \
			-lvfibuzzer \
			-lsvc_powermngt \
			-lsvc_led \
			-lvfisysinfo \
			-lvfisysbar \
			-lsqlite \
			-lexpat \
			-linf \
			-lcom \
			-lccp \
			-levt \
			-ltec \
			-lmsr \
			-lEMV_CT_Framework \
			-lEMV_CT_Client \
			-lEMV_CT_Link \
			-lEMV_CTLS_Framework \
			-lEMV_CTLS_Client \
			-lEMV_CTLS_Link \
			-lNFC_Framework \
			-lNFC_Client \
			-lsvc_tms \
			-lUtils \
			-lseccmd-static \
			-lvfisec \
			-lsvc_sound \
			-lcrypto	\
			-lvfisyspm \
			-lsvc_sysinfo
			
ADK_INCLUDES= -I$(ADK_PATH)\include \
				-I$(ADK_PATH)\usr\include \
				-I$(ADK_PATH)\usr\local \
				-I$(ADK_PATH)\usr\local\include
CORE_INCLUDES= -IC:\VDE\workspace\adc-lac-corebasedapps-visanet-mx\core\src

			
SOURCES := $(wildcard SRC/*.cpp) $(wildcard SRC/**/*.cpp) 
APP_OBJECTS := $(patsubst %.cpp, %.o, ${SOURCES})
APP_OBJECTSX := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.o, $(notdir ${SOURCES})))

$(OUT_DIR)\$(TARGET_FILE) : $(APP_OBJECTS)
	@echo  Linking...
	@echo $(LINKER) -o $(OUT_DIR)\$(TARGET_FILE) $(LOPTIONS) $(APP_OBJECTSX) $(CORE_LIB_PATH)\$(CORE_LIB) -L$(SDK_LIB_PATH)\lib -L$(SDK_LIB_PATH)\usr\lib -L$(SDK_LIB_PATH)\usr\local\lib -L$(SDK_LIB_PATH)\usr\local\lib\svcmgr $(SDK_LIBS) -L$(ADK_LIB_PATH) $(ADK_LIBS) -L$(CORE_LIB_PATH) 
	@$(LINKER) -o $(OUT_DIR)\$(TARGET_FILE) $(LOPTIONS) $(APP_OBJECTSX) $(CORE_LIB_PATH)\$(CORE_LIB) -L$(SDK_LIB_PATH)\lib -L$(SDK_LIB_PATH)\usr\lib -L$(SDK_LIB_PATH)\usr\local\lib -L$(SDK_LIB_PATH)\usr\local\lib\svcmgr $(SDK_LIBS) -L$(ADK_LIB_PATH) $(ADK_LIBS) -L$(CORE_LIB_PATH) 
	
$(APP_OBJECTS) : %.o : %.cpp
	@echo  Compiling $<
	@echo $(COMPILER) $(COPTIONS) -I$(SDK_INCLUDES) -I$(SDK_INCLUDES_EXTRA)\usr\local\include -I$(SDK_INCLUDES_EXTRA)\usr\include -I$(EOS_INCLUDES) $(ADK_INCLUDES) $(CORE_INCLUDES) -o $(OBJ_DIR)/$(notdir $@) $<
	@$(COMPILER) $(COPTIONS) -I$(SDK_INCLUDES) -I$(SDK_INCLUDES_EXTRA)\usr\local\include -I$(SDK_INCLUDES_EXTRA)\usr\include -I$(EOS_INCLUDES) $(ADK_INCLUDES) $(CORE_INCLUDES) -o $(OBJ_DIR)/$(notdir $@) $<

# PCH is built just like all other source files
pch.h.gch: 
	@echo Compiling precompiled header
	@echo $(COMPILER) $(COPTIONS) $(ADK_INCLUDES) $(CORE_INCLUDES)  $(SOURCE_DIR)/pch.h -o $(SOURCE_DIR)/pch.h.gch 
	@$(COMPILER) $(COPTIONS) $(ADK_INCLUDES) $(CORE_INCLUDES)  $(SOURCE_DIR)/pch.h -o $(SOURCE_DIR)/pch.h.gch 
