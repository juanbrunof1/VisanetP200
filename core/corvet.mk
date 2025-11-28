SOURCE_DIR=src
OBJ_DIR=obj
OUT_DIR=out
TARGET_FILE=$(APP_NAME).a

ADK_INCLUDES = -I$(ADK_PATH)\include \
		-I$(ADK_PATH)\usr\local\include \
		-I$(ADK_PATH)\usr\include

ifeq "$(PLATFORM)" "EVO"
	SDK_INCLUDES = -I$(SDK_PATH)\include
	EOS_INCLUDES = -I$(EOS_PATH)\include
	EOS_SDK_INCLUDES = -I$(EOS_SDK_PATH)\include
else
	SDK_INCLUDES = -I$(SDK_PATH)\usr\include \
				   -I$(SDK_PATH)\usr\local\include	
	EOS_INCLUDES =
	EOS_SDK_INCLUDES =
endif

SOURCES := $(wildcard SRC/*.cpp) $(wildcard SRC/**/*.cpp)
APP_OBJECTS := $(patsubst %.cpp, %.o, ${SOURCES})
#APP_OBJECTSX := $(addprefix $(OBJ_DIR)/, $(patsubst %.cpp, %.o, $(notdir ${SOURCES})))
APP_OBJECTSX := $(patsubst %.cpp, %.o, ${SOURCES})

$(OUT_DIR)\$(TARGET_FILE) : $(APP_OBJECTS)
	@echo Linking...	
ifeq "$(PLATFORM)" "EVO"
	@$(LINKER) $(LOPTIONS) $(APP_OBJECTSX) -o $(OUT_DIR)\$(TARGET_FILE) 
else
	@echo $(LINKER) rcs $(OUT_DIR)\$(TARGET_FILE) $(APP_OBJECTSX)  
	@$(LINKER) rcs $(OUT_DIR)\$(TARGET_FILE) $(APP_OBJECTSX)  
endif

$(APP_OBJECTS) : %.o : %.cpp
	@echo  Compiling... $<
	@echo $(COMPILER) $(COPTIONS) $(ADK_INCLUDES) $(SDK_INCLUDES) $(EOS_SDK_INCLUDES) $(EOS_INCLUDES) -o $@ $<
	@$(COMPILER) $(COPTIONS) $(ADK_INCLUDES) $(SDK_INCLUDES) $(EOS_SDK_INCLUDES) $(EOS_INCLUDES) -o $@ $<
		 