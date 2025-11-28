import sys
import os
import datetime
import subprocess
import shutil

# Global vars #################################################################################

strAppName="corvet"
strPlatform=""
strToolChainPath=""
strSDKPath=""
strEOSPath=""
strADKPath=""
strCompilerPath=""
strLinkerPath=""
strCompilerOptions=""
strLinkerOptions=""
strEOSSDKPath=""
strEOSSDKIncludes=""
strSDKLibPath=""
strSDKIncludes=""
strCTLSLibPath=""

# Common functions ############################################################################

def createFoldersStructure():

	if os.path.exists(".\\out"):
		shutil.rmtree(".\\out")
	
	os.makedirs(".\\out")

#----------------------------------------------------------------------------------------------

def setEVOConfig():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strEOSPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	global strSDKLibPath
	global strSDKIncludes
	global strEOSIncludes
	global strCTLSLibPath
	global strTarExePath
	global strEOSSDKPath
	global strEOSSDKIncludes
	
	strToolChainPath =  os.environ.get("CORVET_EVO_TOOLCHAIN_PATH")
	strSDKPath = os.environ.get("CORVET_EVO_SDK_PATH")
	strADKPath = os.environ.get("CORVET_EVO_ADK_PATH")
	strEOSPath = os.environ.get("CORVET_EVO_EOS_PATH")

	
	strToolChainPath =  os.environ.get("CORVET_EVO_TOOLCHAIN_PATH")
	strSDKPath = os.environ.get("CORVET_EVO_SDK_PATH")
	strSDKLibPath = strSDKPath + r"\lib"
	strSDKIncludes = strSDKPath + r"\include"
	strEOSSDKPath = os.environ.get("CORVET_EVO_EOS_SDK_PATH")
	strEOSSDKIncludes= strEOSSDKPath + r"\include"
	strEOSPath = os.environ.get("CORVET_EVO_EOS_PATH")
	strADKPath = os.environ.get("CORVET_EVO_ADK_PATH")
	strCTLSLibPath = os.environ.get("CORVET_EVO_CTLS_PATH")
	strCompilerPath = os.environ.get("CORVET_EVO_COMPILER_PATH")
	strLinkerPath = os.environ.get("CORVET_EVO_LINKER_PATH")
	strCompilerOptions = r"-c -g -p -vsoapp -DLOGAPI_ENABLE_DEBUG -D_DEBUG -DVFI_GUIPRT_IMPORT -DVFI_IPC_DLL_IMPORT -DVFI_SYSINFO_DLL_IMPORT -DVFI_SYSBAR_DLL_IMPORT -DVFI_MAC_DLL_IMPORT -D_VRXEVO -DVFI_COM_DLL_IMPORT -D_EXCEPTION_LOGGING -DLIB_CONFIG -DVFI_GUIPRT_IMPORT -DVFI_SYSBAR_DLL_IMPORT -DVFI_POSIX_IMPORT -DVFI_SEC_DLL_IMPORT -armcc,--diag-suppress=1300"
	strLinkerOptions = r"-p -map -symbols -xref -shlpic"
	
		
#----------------------------------------------------------------------------------------------

def setVOSConfig():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	strToolChainPath = os.environ.get("CORVET_VOS_TOOLCHAIN_PATH")
	strSDKPath = os.environ.get("CORVET_VOS_SDK_PATH")
	strADKPath = os.environ.get("CORVET_VOS_ADK_PATH")
	strCompilerPath = os.environ.get("CORVET_VOS_COMPILER_PATH")
	strLinkerPath = os.environ.get("CORVET_VOS_LINKER_PATH")
	strCompilerOptions = r"-c -Wno-write-strings -D__VOS_DEBUG -D__arm -pthread -DTIXML_USE_STL"
	#strLinkerOptions = r"--sysroot=%SDK_PATH% -Wl,-rpath=%SDK_PATH%\usr\local\lib\svcmgr -W1, -unresolved-symbols=ignore-in-shared-libs"

#----------------------------------------------------------------------------------------------

def setVOS2Config():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	strToolChainPath = os.environ.get("CORVET_VOS2_TOOLCHAIN_PATH")
	strSDKPath = os.environ.get("CORVET_VOS2_SDK_PATH")
	strADKPath = os.environ.get("CORVET_VOS2_ADK_PATH")
	strCompilerPath = os.environ.get("CORVET_VOS2_COMPILER_PATH")
	strLinkerPath = os.environ.get("CORVET_VOS2_LINKER_PATH")
	strCompilerOptions = r"-c -Wno-write-strings -D__VOS_DEBUG -D__arm -pthread -DTIXML_USE_STL"
	#strLinkerOptions = r"--sysroot=%SDK_PATH% -Wl,-rpath=%SDK_PATH%\lib -W1, -rpath=$(VOS2SDK)\usr\lib -Wl, -rpath=%SDK_PATH%\usr\local\lib\svcmgr -W1, -rpath=%SDK_PATH%\usr\local\lib -W1,-rpath=%SDK_PATH%\usr\lib -W1, -unresolved-symbols=ignore-in-shared-libs"
#----------------------------------------------------------------------------------------------

def checkEnviroment():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	varsList = []
	
	os.system("setenv.bat")
	
	varsList.append("CORVET_GNU_PATH")
	
	varsList.append("CORVET_EVO_TOOLCHAIN_PATH")
	varsList.append("CORVET_EVO_SDK_PATH")
	varsList.append("CORVET_EVO_ADK_PATH")
	varsList.append("CORVET_EVO_COMPILER_PATH")
	varsList.append("CORVET_EVO_LINKER_PATH")

	varsList.append("CORVET_VOS_TOOLCHAIN_PATH")
	varsList.append("CORVET_VOS_SDK_PATH")
	varsList.append("CORVET_VOS_ADK_PATH")
	varsList.append("CORVET_VOS_COMPILER_PATH")
	varsList.append("CORVET_VOS_LINKER_PATH")

	varsList.append("CORVET_VOS2_TOOLCHAIN_PATH")
	varsList.append("CORVET_VOS2_SDK_PATH")
	varsList.append("CORVET_VOS2_ADK_PATH")
	varsList.append("CORVET_VOS2_COMPILER_PATH")
	varsList.append("CORVET_VOS2_LINKER_PATH")
	
	for envVar in varsList:	
		try:  
			envVarValue = os.environ[envVar]
		except KeyError: 
	   		print ("ERROR: variable %s not found!" %envVar)
	   		sys.exit(1)


#----------------------------------------------------------------------------------------------

def checkEnviroment():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	varsList = []
	
	os.system("setenv.bat")
	
	varsList.append("CORVET_GNU_PATH")
	varsList.append("CORVET_TOOLS_PATH")
	
	varsList.append("CORVET_EVO_TOOLCHAIN_PATH")
	varsList.append("CORVET_EVO_SDK_PATH")
	varsList.append("CORVET_EVO_ADK_PATH")
	varsList.append("CORVET_EVO_COMPILER_PATH")
	varsList.append("CORVET_EVO_LINKER_PATH")
	varsList.append("CORVET_EVO_TAR_PATH")
	varsList.append("CORVET_EVO_EOS_SDK_PATH");
	varsList.append("CORVET_EVO_EOS_PATH");
	varsList.append("CORVET_EVO_CTLS_PATH");
	varsList.append("CORVET_EVO_OS_PATH");

	varsList.append("CORVET_VOS_TOOLCHAIN_PATH")
	varsList.append("CORVET_VOS_SDK_PATH")
	varsList.append("CORVET_VOS_ADK_PATH")
	varsList.append("CORVET_VOS_COMPILER_PATH")
	varsList.append("CORVET_VOS_LINKER_PATH")
	varsList.append("CORVET_VOS_TAR_PATH")

	varsList.append("CORVET_VOS2_TOOLCHAIN_PATH")
	varsList.append("CORVET_VOS2_SDK_PATH")
	varsList.append("CORVET_VOS2_ADK_PATH")
	varsList.append("CORVET_VOS2_COMPILER_PATH")
	varsList.append("CORVET_VOS2_LINKER_PATH")
	varsList.append("CORVET_VOS2_TAR_PATH")
	varsList.append("CORVET_VOS2_OS_PATH")
	
	for envVar in varsList:	
		try:  
			envVarValue = os.environ[envVar]
		except KeyError: 
	   		print ("ERROR: variable %s not found!" %envVar)
	   		sys.exit(1)

def doClean():
	print("Cleaning project...")
	
	for file in os.listdir("./out"):
		os.remove(os.path.join("./out", file))
		
	for root, dirs, files in os.walk(".", topdown=False):
		for name in files:
			if name.endswith(".o"):
				os.remove(os.path.join(root, name))	
	print("Done.")

# MAIN PROGRAM ################################################################################
	
# Check Arguments -----------------------------------------------------------------------------

if(len(sys.argv) == 2 and sys.argv[1].upper()=="CLEAN"):
	doClean()
	quit()

if(not(len(sys.argv)==2)): 
	print("ERROR: Invalid Args!")
	quit()
	
strPlatform = sys.argv[1];

if(not(strPlatform=="EVO" or strPlatform=="VOS" or strPlatform=="VOS2")):
	print("ERROR: Invalid Plaform!")
	quit()
	
# Check Arguments -----------------------------------------------------------------------------

print("###############################################################################")
print("App       : " + strAppName)
print("Platform  : " + strPlatform)
from datetime import datetime
print("Start Time: " + datetime.now().strftime('%H:%M:%S'))
print("-------------------------------------------------------------------------------")

checkEnviroment()

if(strPlatform=="VOS"):
	setVOSConfig()
	
if(strPlatform=="VOS2"):
	setVOS2Config()

if(strPlatform=="EVO"):
	setEVOConfig()
		


print("ToolChain : " + strToolChainPath)
print("SDK       : " + strSDKPath)
print("ADK       : " + strADKPath)
#print("Compiler  : " + strCompilerPath)
#print("Linker    : " + strLinkerPath)
print("-------------------------------------------------------------------------------")

print("Setting enviroment vars...")
os.environ["APP_NAME"] = strAppName
os.environ["PLATFORM"] = strPlatform
os.environ["TOOLCHAIN_PATH"] = strToolChainPath
os.environ["SDK_PATH"] = strSDKPath
os.environ["SDK_LIB_PATH"] = strSDKLibPath
os.environ["SDK_INCLUDES"] = strSDKIncludes
os.environ["EOS_SDK_PATH"] = strEOSSDKPath
os.environ["EOS_SDK_INCLUDES"] = strEOSSDKIncludes
os.environ["ADK_PATH"] = strADKPath
os.environ["COMPILER"] = strCompilerPath
os.environ["LINKER"] = strLinkerPath
os.environ["COPTIONS"] = strCompilerOptions
os.environ["LOPTIONS"] = strLinkerOptions
os.environ["VRXSDK"] = os.environ["CORVET_EVO_TOOLCHAIN_PATH"]					# Used by linker (EVO)
os.environ["CTLS_LIB_PATH"] = strCTLSLibPath



print("Creating required folders...")
createFoldersStructure()

result = os.system(os.environ["CORVET_GNU_PATH"]+r"\bin\\make.exe -j5 --file " + strAppName + ".mk")

result >> 8
if(result!=0):
	print("")
	print("> Compilation error.")
	sys.exit()

print("-------------------------------------------------------------------------------")
print("End Time:   " + datetime.now().strftime('%H:%M:%S'))


