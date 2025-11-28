import sys
import os
import datetime
import subprocess
import shutil
from distutils.dir_util import copy_tree
import time
import distutils
import fnmatch
import calendar


# Global vars #################################################################################
print("> Global vars...")
strCurDir = os.getcwd()
strOutputDir = ""
strAppName=""
strAppNameTarget="RefApp"
strAppVersion=""
strPlatform=""
strPackType=""
strDontBuild=""
strToolChainPath=""
strSDKPath=""
strEOSSDKPath=""
strEOSSDKIncludes=""
strADKPath=""
strCompilerPath=""
strLinkerPath=""
strCompilerOptions=""
strLinkerOptions=""
strSDKLibPath=""
strADKlibPath=""
strSDKIncludes=""
strSDKIncludesExtra=""
strEOSIncludes=""
strCTLSLibPath=""
strResourcesFolder= strCurDir + "\\resources"
strTarFileName=""
strTerminal="P200"
lstBundleFiles = []

print("strCurDir			: " + strCurDir)
print("strResourcesFolder	: " + strResourcesFolder)
# Common functions / structures ###############################################################

class FileInfo():
	def __init__(self, name, signed, extractTGZ, GID, drive):
		self.name = name
		self.signed = signed
		self.extractTGZ = extractTGZ
		self.GID = GID
		self.drive = drive

def createFoldersStructure():
	global strOutputDir
	
	os.chdir(strCurDir)

	if(strDontBuild=="false"):
		if os.path.exists(".\\out"):
			shutil.rmtree(".\\out")
			time.sleep(1)	
		os.makedirs(".\\out")
		
	if os.path.exists(".\\bundle"):
		shutil.rmtree(".\\bundle")
		time.sleep(1)
	
	os.makedirs(".\\bundle")
	os.chdir(".\\bundle")
	os.makedirs(".\\" + strPlatform)
	os.chdir(".\\" + strPlatform)
	os.makedirs(".\\temp1")
	os.makedirs(".\\temp2")
	os.makedirs(".\\temp3")
	strOutputDir = os.getcwd()
	os.chdir(strOutputDir)
	os.makedirs(".\\crt")
	#os.makedirs(".\\CONTROL")
	os.chdir(strCurDir)

#----------------------------------------------------------------------------------------------

def setEVOConfig():
	global strToolChainPath
	global strSDKPath
	global strEOSSDKPath
	global strEOSSDKIncludes
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	global strSDKLibPath
	global strSDKIncludes
	global strEOSIncludes
	global strCTLSLibPath
	global strTarExePath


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
	strCompilerOptions = r"-c -p -g -O2 -vsoapp -armcc,--exceptions -armcc,--diag-suppress=1  -armcc,--diag-suppress=1300 -armcc,--diag-suppress=1299 -armcc,--diag-suppress=177 -DP200 -DLOGAPI_ENABLE_DEBUG -D_DEBUG -DVFI_GUIPRT_IMPORT -DVFI_IPC_DLL_IMPORT -DVFI_SYSINFO_DLL_IMPORT -DVFI_SYSBAR_DLL_IMPORT -DVFI_MAC_DLL_IMPORT -D_VRXEVO -DVFI_COM_DLL_IMPORT -D_EXCEPTION_LOGGING -DLIB_CONFIG -DVFI_GUIPRT_IMPORT -DVFI_SYSBAR_DLL_IMPORT -DVFI_POSIX_IMPORT -DVFI_SEC_DLL_IMPORT"
	strLinkerOptions = r"-vsoapp -g -p -map -symbols -xref"
	strTarExePath = os.environ.get("CORVET_EVO_TAR_PATH")
	
	
#----------------------------------------------------------------------------------------------

def setVOSConfig():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	global strSDKLibPath
	global strTarExePath
	global strSDKIncludes
	global strSDKIncludesExtra
	global strTerminal
	strToolChainPath =  os.environ.get("CORVET_VOS_TOOLCHAIN_PATH")
	strSDKPath = os.environ.get("CORVET_VOS_SDK_PATH")
	strSDKLibPath = strSDKPath
	strADKPath = os.environ.get("CORVET_VOS_ADK_PATH")
	strCompilerPath = os.environ.get("CORVET_VOS_COMPILER_PATH")
	strLinkerPath = os.environ.get("CORVET_VOS_LINKER_PATH")
	strCompilerOptions = r"-c -Wno-write-strings -D__VOS_DEBUG -D__arm -pthread -DTIXML_USE_STL" + " -D_" + strTerminal
	strLinkerOptions = r"--sysroot=" + strSDKPath + " -Wl,-rpath=" + strSDKPath + r"\usr\local\lib\svcmgr -W1, -unresolved-symbols=ignore-in-shared-libs"
	strTarExePath = os.environ.get("CORVET_VOS_TAR_PATH")
	strSDKIncludes = strADKPath + r"\include"
	strSDKIncludesExtra = strSDKPath
	
#----------------------------------------------------------------------------------------------

def setVOS2Config():
	global strToolChainPath
	global strSDKPath
	global strADKPath
	global strCompilerPath
	global strLinkerPath
	global strCompilerOptions
	global strLinkerOptions
	global strSDKLibPath
	global strSDKIncludes
	global strTarExePath
	global strSDKIncludesExtra
	global strTerminal
    #global strADKlibPath
	strToolChainPath =  os.environ.get("CORVET_VOS2_TOOLCHAIN_PATH")
	strSDKPath = os.environ.get("CORVET_VOS2_SDK_PATH")
	strADKPath = os.environ.get("CORVET_VOS2_ADK_PATH")	
	strSDKLibPath = strSDKPath
	strADKlibPath = strADKPath + r"\lib"
	strCompilerPath = os.environ.get("CORVET_VOS2_COMPILER_PATH")
	strLinkerPath = os.environ.get("CORVET_VOS2_LINKER_PATH")   
	strCompilerOptions = r"-c -Wno-write-strings -D__VOS_DEBUG -D__arm -pthread -DTIXML_USE_STL" + " -D_" + strTerminal
	#print("strCompilerOptions : " + strCompilerOptions)
	strLinkerOptions = r"-Wl,-rpath=" + strSDKPath + r"\usr\lib -Wl,-rpath=" + strSDKPath + r"\usr\local\lib -Wl,-rpath=" + strSDKPath + r"\lib -Wl,-rpath=" + strSDKPath + r"\usr\local\lib\svcmgr"
	strTarExePath = os.environ.get("CORVET_VOS2_TAR_PATH")
	strSDKIncludes = strSDKPath + r"\include"
	strSDKIncludesExtra = strSDKPath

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


def setVOS2BaseFilesList():
	global strADKPath
	global strOutputDir
	print("> Base Files List...")
	print("strPackType : " + strPackType)	
	if(strPackType=="PACK1"):	
		lstBundleFiles.append(FileInfo(os.environ["CORVET_VOS2_OS_PATH"], 0, 1, "", ""))		# OS. Must go first
		
	if(strPackType=="PACK1" or strPackType=="PACK2"):
		strSourceFolder = strADKPath + "\\load\\solutions\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, '*vos2-sys_all*.tgz'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 0, 1, "", ""))
			if fnmatch.fnmatch(file, '*vos2-usr_all*.tgz'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "", ""))		
		
		strSourceFolder = strADKPath + "\\load\\sysinfo\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, '*dl.mac-remove*prod.tgz'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 0, 1, "", ""))
					
		strSourceFolder = strADKPath + "\\load\\sec\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.sec-scapp*.tar'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "", ""))
				
		strSourceFolder = strCurDir + "\\prerequisitos\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, '*.tar'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "", ""))	
		
	print("> Final Base Files List...")
#----------------------------------------------------------------------------------------------
		
def setVOSBaseFilesList():
	global strADKPath
	global strOutputDir
	
	if(strPackType=="PACK1"):	
		lstBundleFiles.append(FileInfo(os.environ["CORVET_VOS_OS_PATH"], 0, 1, "", ""))		# OS. Must go first
		
	if(strPackType=="PACK1" or strPackType=="PACK2"):
		strSourceFolder = strADKPath + "\\load\\solutions\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, '*vos-sys_all*.tgz'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 0, 1, "", ""))
			if fnmatch.fnmatch(file, '*vos-usr_all*.tgz'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "", ""))		
		
		strSourceFolder = strADKPath + "\\load\\sysinfo\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, '*dl.mac-remove*prod.tgz'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 0, 1, "", ""))
					
		strSourceFolder = strADKPath + "\\load\\sec\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.sec-scapp*.tar'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "", ""))	
				
		strSourceFolder = strCurDir + "\\prerequisitos\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, '*.tar'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "", ""))	
		
#----------------------------------------------------------------------------------------------
		
def setEVOBaseFilesList():
	global strADKPath
	global strOutputDir
	
	if(strPackType=="PACK1"):	
		lstBundleFiles.append(FileInfo(os.environ["CORVET_EVO_OS_PATH"], 0, 0, "", ""))		# OS. Must go first		
		lstBundleFiles.append(FileInfo(os.environ["CORVET_EVO_EOS_PATH"], 0, 0, "1", "I"))
		
	if(strPackType=="PACK1" or strPackType=="PACK2"):
		strSourceFolder = strADKPath + "\\load\\emv\\"
		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "emv\\dl.libEMV_CTLS_Client.so.12.7.0.zip", 1, 1, "1", "I"))		
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libEMV_CTLS_Client.so.*.*.*[0-9].zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
				
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "emv\\dl.libEMV_CTLS_Framework.so.5.7.0+VFI.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libEMV_CTLS_Framework.so.*.*.*+VFI.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "emv\\dl.libEMV_CT_Client.so.7.2.0.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libEMV_CT_Client.so.*.*.*[0-9].zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "emv\\dl.libEMV_CT_Framework.so.4.2.0+VEL.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libEMV_CT_Framework.so.*.*.*+VEL.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "emv\\dl.libEMV_CT_VelocityK.so.2.2.0+VEL7.0.1.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libEMV_CT_VelocityK.so.*.*.*+VEL*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "emv\\dl.libTLV_Util.so.2.2.0.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libTLV_Util*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
				
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "com\\dl.com-2.9.3-178.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\com\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.com-[0-9]*[!VATS].zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
				
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "posix\\dl.libposix-1.7.5-1.zip", 1, 1, "1", "I"))				
		strSourceFolder = strADKPath + "\\load\\posix\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libposix-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
				
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "inf\\dl.inf-1.11.3.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\inf\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.inf-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "guiprt\\dl.libcpapp-2.13.5-1.zip", 1	, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\guiprt\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libcpapp-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "guiprt\\dl.guiprtserver-2.13.5-1.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.guiprtserver-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "guiprt\\dl.libvfiguiprt-2.13.5-1.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libvfiguiprt-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "ipc\\dl.libvfiipc-1.8.1-1.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\ipc\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libvfiipc-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "sqlite\\dl.sqlite-1.2.9.zip", 1, 1, "1", "I"))	
		strSourceFolder = strADKPath + "\\load\\sqlite\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.sqlite-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "expat\\dl.expat-1.0.7.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\expat\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.expat-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "sysinfo\\dl.libsysbar-3.26.0.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\sysinfo\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libsysbar-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "sysinfo\\dl.libsysinfo-3.26.0.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libsysinfo-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "sysinfo\\dl.asl-0.6.3.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.asl-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "evt\\dl.libevt-2.4.0.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\evt\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libevt-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "sec\\dl.sec-1.5.11-80.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\sec\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.sec-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		#		lstBundleFiles.append(FileInfo(strSourceFolder + "log\\dl.liblog-2.2.7.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\log\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.liblog-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
				
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "log\\dl.syslog-2.2.7.zip", 1, 1, "1", "I"))
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.syslog-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))

		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "msr\\dl.libmsr-2.5.2-29.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\msr\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libmsr-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))
		
		#		lstBundleFiles.append(FileInfo(strSourceFolder + "tec\\dl.libtec-2.4.3-36.zip", 1, 1, "1", "I"))
		strSourceFolder = strADKPath + "\\load\\tec\\"
		for file in os.listdir(strSourceFolder):
			if fnmatch.fnmatch(file, 'dl.libtec-[0-9]*.zip'):
				lstBundleFiles.append(FileInfo(strSourceFolder + file, 1, 1, "1", "I"))		
		
		
#----------------------------------------------------------------------------------------------
		
def emptyFolder(folder, extension):
	for dirpath, dirnames, filenames in os.walk(folder):
		for filename in filenames:
			if(extension):
				if filename.endswith("."+extension):
					os.unlink(os.path.join(dirpath, filename))
			else:
				os.unlink(os.path.join(dirpath, filename))

#----------------------------------------------------------------------------------------------
				
def printUsageInfo():
	print("USAGE:")
	print("    python.exe build.by (APPNAME) (VERSION) (PLATFORM) (PACKTYPE)")
	print("    PLATFORM : EVO / VOS / VOS2")
	print("    PACKTYPE : PACK1 (OS+ADK+APP")
	print("               PACK2 (ADK+APP")
	print("               PACK3 (APP)")
	print("    DONTBUILD: true/false")

#----------------------------------------------------------------------------------------------
	
def packVOSVOS2():

	print("> Packing base software...")
	
	for i in range(len(lstBundleFiles)):
		os.chdir(strOutputDir)	
		emptyFolder(strTempDir, "")
		if(lstBundleFiles[i].extractTGZ==0):
			print ("> Copying file ... " + lstBundleFiles[i].name)
			shutil.copy(lstBundleFiles[i].name, strTempDir3)
		else:
			print ("> Extracting file ..." + lstBundleFiles[i].name)
			print(strTarExePath + " --extract --file=" + lstBundleFiles[i].name + " -C ./temp1 --no-anchored --force-local --wildcards '*.tgz'")
			#os.system(strTarExePath + " --extract --file=" + lstBundleFiles[i].name + " -C ./temp1 --no-anchored --force-local --wildcards '*.tgz'")
			os.system("C:\\PROGRA~1\\7-Zip\\7z.exe x " +  lstBundleFiles[i].name + " -so | C:\\PROGRA~1\\7-Zip\\7z.exe x -aoa -si -ttar -o.\\temp1 ")
			print("---")
			if(lstBundleFiles[i].signed==0):
				print(strTarExePath + " --extract --file=" + lstBundleFiles[i].name + " -C ./temp1 --no-anchored --force-local --wildcards '*.p7s'")
				#os.system(strTarExePath + " --extract --file=" + lstBundleFiles[i].name + " -C ./temp1 --no-anchored --force-local --wildcards '*.p7s'")
				os.system("C:\\PROGRA~1\\7-Zip\\7z.exe x " +  lstBundleFiles[i].name + " -so | C:\\PROGRA~1\\7-Zip\\7z.exe x -aoa -si -ttar -o.\\temp1 ")
				print("---")
			else:
				for file in os.listdir(strTempDir):
					if file.endswith(".tgz"):
						#os.system(strTarExePath + " --extract --file=" + strTempDir + "\\" + file + " -C ./temp2 --no-anchored --force-local")
						os.system("C:\\PROGRA~1\\7-Zip\\7z.exe x " + strTempDir + "\\" + file  + " -so | C:\\PROGRA~1\\7-Zip\\7z.exe x -aoa -si -ttar -o.\\temp2")
						emptyFolder(strTempDir2, "p7s")
						emptyFolder(strTempDir2, "tgz")
						for fileTAR in os.listdir(strTempDir2):
							if fileTAR.endswith(".tar"):
								os.system("FileSignature.exe -C " + strTempDir2 + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + fileTAR + " -SM")
						os.remove(strTempDir + "\\" + file)
						os.chdir(strTempDir2)
						print(strTarExePath + " -czf " + strTempDir + "\\" + file + " * --no-anchored --force-local --mode=755")
						os.system("C:\\PROGRA~1\\7-Zip\\7z.exe" + " a -ttar -so " + "cert_pkg-1.0.tar | C:\\PROGRA~1\\7-Zip\\7z.exe a -si -tgzip " + strTempDir + "\\" + file )
						#os.system(strTarExePath + " -czf " + strTempDir + "\\" + file + " * --no-anchored --force-local --mode=755")
						print("---")
						os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir + "\\" + file + " -SM")			
						emptyFolder(strTempDir2,"")
						os.chdir(strOutputDir)
						
		for file in os.listdir(strTempDir):
			if(os.path.exists(strTempDir3 + "\\" + file)):
				os.remove(strTempDir3 + "\\" + file)
				time.sleep(0.2)
			shutil.move(strTempDir + "\\" + file, strTempDir3)

	print("-------------------------------------------------------------------------------")	
	print("> Packing Application...")

	#Create outer CONTROL info --------------------------------

	emptyFolder(strTempDir, "")
	os.chdir(strTempDir)
	print("strTempDir	: " + strTempDir)
	if os.path.exists(".\\CONTROL"):
		shutil.rmtree(".\\CONTROL")

	if os.path.exists(".\\CONTROL"):
		shutil.rmtree(".\\CONTROL")
	os.makedirs(".\\CONTROL")
	os.chdir(".\\CONTROL")

	fileObj = open("control", "w")
	fileObj.write("Package: " + strAppName + "\n")
	fileObj.write("User: usr1\n")
	fileObj.write("Version: " + strAppVersion + "\n")
	fileObj.close()

	fileObj = open("remove", "w")
	fileObj.write("removeresources\n")
	fileObj.write("removefonts\n")
	fileObj.close()

	#Create fonts package --------------------------------------
	print("> Create fonts package...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)

	distutils.dir_util._path_created = {}
	copy_tree(strResourcesFolder + "\\fonts", ".")
	print("strResourcesFolder	: " + strResourcesFolder)
	print("strTarExePath	: " + strTarExePath)
	os.system(strTarExePath + " -cf " + "pkg.dl.fonts.tar" + " * --mode=755")		
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.fonts.tar" + " -SM")
	
	shutil.move(strTempDir2 + "\\" + "pkg.dl.fonts.tar", strTempDir)
	shutil.move(strTempDir2 + "\\" + "pkg.dl.fonts.tar.p7s", strTempDir)
	print("strOutputDir	: " + strOutputDir)
	print("strTempDir2	: " + strTempDir2)
	#Create resources package ----------------------------------
	print("> Create resources package...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)

	distutils.dir_util._path_created = {}
	copy_tree(strResourcesFolder + "\\www", ".")
	os.system(strTarExePath + " -cf " + "pkg.dl.resources.tar" + " * --mode=777")		
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.resources.tar" + " -SM")		

	shutil.move(strTempDir2 + "\\" + "pkg.dl.resources.tar", strTempDir)
	shutil.move(strTempDir2 + "\\" + "pkg.dl.resources.tar.p7s", strTempDir)

	#Database --------------------------------------------------
	print("> Database...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)

	distutils.dir_util._path_created = {}
	copy_tree(strResourcesFolder + "\\database", ".")
	os.system(strTarExePath + " -cf " + "pkg.dl.database.tar" + " * --mode=755")
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.database.tar" + " -SM")

	shutil.move(strTempDir2 + "\\" + "pkg.dl.database.tar", strTempDir)
	shutil.move(strTempDir2 + "\\" + "pkg.dl.database.tar.p7s", strTempDir)

	#VSS package -----------------------------------------------
	print("> VSS...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)

	distutils.dir_util._path_created = {}
	copy_tree(strResourcesFolder + "\\VSS", ".")
	os.system(strTarExePath + " -cf " + "pkg.dl.vss.tar" + " * --mode=755")		
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.vss.tar" + " -SM")		

	shutil.move(strTempDir2 + "\\" + "pkg.dl.vss.tar", strTempDir)
	shutil.move(strTempDir2 + "\\" + "pkg.dl.vss.tar.p7s", strTempDir)
	#if(strPackType=="PACK1" or strPackType=="PACK2"):		
	#	os.chdir(strOutputDir)
	#	shutil.rmtree(strTempDir2)
	#	distutils.dir_util._path_created = {}
	#	os.makedirs(strTempDir2)
	#	os.chdir(strTempDir2)

	#	distutils.dir_util._path_created = {}
	#	copy_tree(strResourcesFolder + "\\vss", ".")
	#	os.system(strTarExePath + " -cf " + "pkg.dl.vss.tar" + " * --mode=755")
	#	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.vss.tar" + " -SM")

	#	shutil.move(strTempDir2 + "\\" + "pkg.dl.vss.tar", strTempDir)
	#	shutil.move(strTempDir2 + "\\" + "pkg.dl.vss.tar.p7s", strTempDir)
	#CFG package -----------------------------------------------
	print("> CFG...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)

	distutils.dir_util._path_created = {}
	copy_tree(strResourcesFolder + "\\cfgs", ".")
	os.system(strTarExePath + " -cf " + "pkg.dl.cfgs.tar" + " * --mode=755")		
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.cfgs.tar" + " -SM")		

	shutil.move(strTempDir2 + "\\" + "pkg.dl.cfgs.tar", strTempDir)
	shutil.move(strTempDir2 + "\\" + "pkg.dl.cfgs.tar.p7s", strTempDir)
	
	#SCAPP package -----------------------------------------------
	print("> SCAPP...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)

	distutils.dir_util._path_created = {}
	copy_tree(strResourcesFolder + "\\scapp", ".")
	os.system(strTarExePath + " -cf " + "pkg.dl.scapp.tar" + " * --mode=755")		
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + "pkg.dl.scapp.tar" + " -SM")		

	shutil.move(strTempDir2 + "\\" + "pkg.dl.scapp.tar", strTempDir)
	shutil.move(strTempDir2 + "\\" + "pkg.dl.scapp.tar.p7s", strTempDir)
	
	#App's binaries --------------------------------------------
	print("> App's binaries...")
	os.chdir(strOutputDir)
	shutil.rmtree(strTempDir2)
	distutils.dir_util._path_created = {}
	os.makedirs(strTempDir2)
	os.chdir(strTempDir2)


	if os.path.exists(".\\CONTROL"):
		shutil.rmtree(".\\CONTROL")

	if os.path.exists(".\\CONTROL"):
		shutil.rmtree(".\\CONTROL")
	os.makedirs(".\\CONTROL")
	os.chdir(".\\CONTROL")

	fileObj = open("control", "w")
	fileObj.write("Package: " + strAppName + "\n")
	fileObj.write("User: usr1\n")
	fileObj.write("Version: " + strAppVersion + "\n")
	fileObj.write("Group: system\n")
	fileObj.close()

	fileObj = open("start", "w")
	fileObj.write(strAppName + "\n")
	fileObj.close()

	os.chdir("..")

	#shutil.copy(strCurDir + "\\config\\scapp.cfg", ".")
	#shutil.copy(strCurDir + "\\config\\01.cfg", ".")
	#shutil.copy(strCurDir + "\\config\\scapp.cfg", ".")
	shutil.copy(strCurDir + "\\out\\" + strAppName, ".")
	# Cambio 13may21
	#shutil.copy(strCurDir + "\\syslog.conf", ".")
	#shutil.copy(strCurDir + "\\..\\resources\\config\\config.usr1", ".\\CONTROL")
	
	
	f=open(strCurDir + "\\config\\version.txt","w")
	f.write(strAppVersion)
	f.close()
	
	#shutil.copy(strCurDir + "\\config\\version.txt", ".")
	#shutil.copy(strCurDir + "\\config\\ecr.xml", ".")
	


	os.makedirs(".\\flash")
	#shutil.copy(strCurDir + "\\config\\master.db", ".\\flash")
	shutil.copy(strCurDir + "\\config\\dictionary.db", ".\\flash")
	shutil.copy(strCurDir + "\\config\\ctls.wav", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_Applications.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Apps_SchemeSpecific.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_Terminal.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_Keys.xml", ".\\flash")
	#shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Terminal.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Keys.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\serial_profile.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\certnew.pem", ".\\flash")
	shutil.copy(strCurDir + "\\config\\emv-desired.xml", ".\\flash")    
	#os.makedirs(".\\flash")
	#if(strPackType=="PACK1" or strPackType=="PACK2" or strPackType=="PACK3"):
	#	shutil.copy(strCurDir + "\\config\\dictionary.db", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\emv-desired.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_Terminal.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_Applications.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Apps_SchemeSpecific.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_Keys.xml", ".\\flash")
	#	#shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Terminal.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Keys.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\serial_profile.xml", ".\\flash")
	#	shutil.copy(strCurDir + "\\config\\certnew.pem", ".\\flash")
    #print("strCurDir	: " + strCurDir)
	os.makedirs(".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider\\1.png", ".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider\\2.png", ".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider\\3.png", ".\\flash\\Slider")
	if(strTerminal=="P200"):
		shutil.copy(strCurDir + "\\config\\Slider\\P200\\idle.gif", ".\\flash\\Slider")
	else:
		if(strTerminal=="P400"):
			shutil.copy(strCurDir + "\\config\\Slider\\P400\\idle.gif", ".\\flash\\Slider")
		else:
			shutil.copy(strCurDir + "\\config\\Slider\\idle.gif", ".\\flash\\Slider")
	
	os.makedirs(".\\lib")
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\svcmgr\\libsvc_logmgr.so", ".\\lib" )
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\svcmgr\\libsvc_usbg.so", ".\\lib" )
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\svcmgr\\libsvc_sound.so", ".\\lib" )
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\svcmgr\\libsvc_mplayer.so", ".\\lib" )    
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\svcmgr\\libsvc_mplayer.so", ".\\lib" )    
	#print("----------------------------------------------------")     
	#print(strSDKPath)    
	#print("----------------------------------------------------")         
	#shutil.copy(strSDKPath + "\\usr\\lib\\libasound.so", ".\\lib" )
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\liblogapi.so", ".\\lib" )
	#shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\libvfisec.so", ".\\lib" )
	shutil.copy(strSDKLibPath + "\\usr\\local\\lib\\svcmgr\\libsvc_security.so", ".\\lib" )
	shutil.copy(strADKPath + "\\lib\\libvfiguiprt.so", ".\\lib" )

	#Final touches ---------------------------------------------
	print("> Final touches...")
	os.chdir(strTempDir2)
	strTarFileName = "pkg." + strAppName + ".tar"
	copy_tree(strOutputDir + "\\crt", strTempDir2 + "\\crt")
	os.system(strTarExePath + " -cf " + strTarFileName + " * --force-local --exclude=" + strTarFileName + " --mode=755")			
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir2 + "\\" + strTarFileName + " -SM")		
	shutil.move(strTempDir2 + "\\" + strTarFileName, strTempDir)
	shutil.move(strTempDir2 + "\\" + strTarFileName + ".p7s", strTempDir)

	distutils.dir_util._path_created = {}
	copy_tree(strOutputDir + "\\crt", strTempDir + "\\crt")


	os.chdir(strTempDir)
	print("strTempDir	: " + strTempDir)
	strTarFileName = "usr1.bundle.dl." + strAppName + ".tgz"
	print("strTarFileName	: " + strTarFileName)
	#os.system(strTarExePath + " -czf " + strTarFileName + " * --force-local --exclude=" + strTarFileName + " --mode=755")			
	os.system("C:\\PROGRA~1\\7-Zip\\7z.exe" + " a -ttar -so " + "usr1.bundle.dl." + strAppName +".tar | C:\\PROGRA~1\\7-Zip\\7z.exe a -si -tgzip " + strTarFileName )
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strTempDir + "\\" + strTarFileName + " -SM")		

	shutil.move(strTarFileName, strTempDir3)
	shutil.move(strTarFileName + ".p7s", strTempDir3)    
	print("strTempDir3	: " + strTempDir3)
	os.chdir(strTempDir3)

	if os.path.exists("mac.tgz"):
		os.remove("mac.tgz")
		os.remove("mac.tgz.p7s")
		
	x = datetime.now()

	strTarFileName = "dl." + strAppName + "_" + str(x.year) + str(x.month) + str(x.day) + "_" + strAppVersion + ".tar"
	os.system(strTarExePath + " -cf " + strTarFileName + " * --force-local --exclude=" + strTarFileName + " --mode=755")			
	print("strTarFileName	: " + strTarFileName)
	print("strOutputDir	: " + strOutputDir)
	shutil.move(strTarFileName, strOutputDir)
	print("> Final touches...")
	
#----------------------------------------------------------------------------------------------
	
def packEVO():
	strFile=""
	fileObj = open(strTempDir3 + "\\pkg_inst.man", "w")

	print("> Packing base software...")
	
	for i in range(len(lstBundleFiles)):
		os.chdir(strOutputDir)	
		emptyFolder(strTempDir, "")
		
		if(lstBundleFiles[i].extractTGZ==0):
			print ("> Copying file ... " + lstBundleFiles[i].name)
			shutil.copy(lstBundleFiles[i].name, strTempDir3)
		else:
			print ("> Extracting file ..." + lstBundleFiles[i].name)
			os.system(strTarExePath + " x -y > nul " + lstBundleFiles[i].name + " -o./temp1")
			#time.sleep(3)
			if(lstBundleFiles[i].signed==0):
				print("Y ACA QUE HACEMOS?")
				#os.system(strTarExePath + " --extract --file=" + lstBundleFiles[i].name + " -C ./temp1 --no-anchored --force-local --wildcards '*.p7s'")
			else:
				os.chdir(strTempDir)
	
				if os.path.exists(".\\SponsorCert.crt"):
					os.remove("SponsorCert.crt")								# The new crt generated by filesignature is "SponsorCertif.crt"
				
				for root, directories, filenames in os.walk(strTempDir):
					for filename in filenames:
						strFile =  os.path.join(root, filename)
						if filename.endswith(".fst"):					
							os.system("FileSignature.exe " + strFile)
			
			os.chdir(strTempDir)
			os.system(strTarExePath + " a -tzip > nul " + os.path.basename(lstBundleFiles[i].name) + " .\\*")
			shutil.move(os.path.basename(lstBundleFiles[i].name), strTempDir3)
			
		fileObj.write(lstBundleFiles[i].drive + ":" + lstBundleFiles[i].GID + "/" + os.path.basename(lstBundleFiles[i].name) + "\n")
						
	
	shutil.copy(os.environ["CORVET_TOOLS_PATH"]+"\\pkg_inst.sdm", strTempDir3)
	shutil.copy(os.environ["CORVET_TOOLS_PATH"]+"\\vfi.p7s", strTempDir3)
	shutil.copy(os.environ["CORVET_TOOLS_PATH"]+"\\vfi.ped", strTempDir3)
	shutil.copy(os.environ["CORVET_TOOLS_PATH"]+"\\vxossign.crt", strTempDir3)
	
	print("-------------------------------------------------------------------------------")	
	print("> Packing Application...")

	emptyFolder(strTempDir, "")
	os.chdir(strTempDir)

	if os.path.exists(".\\1"):
		shutil.rmtree(".\\1")	
	os.makedirs(".\\1")
	
	if os.path.exists(".\\15"):
		shutil.rmtree(".\\15")
	os.makedirs(".\\15")
		
	if os.path.exists(".\\F1"):
		shutil.rmtree(".\\F1")
	os.makedirs(".\\F1")

	if os.path.exists(".\\F15"):
		shutil.rmtree(".\\F15")
	os.makedirs(".\\F15")

	
	#Create fonts package --------------------------------------
	
	copy_tree(strResourcesFolder + "\\fonts\\", ".\\F15\\fonts")
	shutil.rmtree(".\\F15\\fonts\\CONTROL")
		
	#Create resources package ----------------------------------

	copy_tree(strResourcesFolder + "\\www\\www", ".\\15\\www")

	#App's binaries --------------------------------------------
		
	shutil.copy(strCurDir + "\\config\\scapp.cfg", ".\\1")
	shutil.copy(strCurDir + "\\config\\01.cfg", ".\\1")
	shutil.copy(strCurDir + "\\config\\scapp.cfg", ".\\1")

	shutil.copy(strCurDir + "\\config\\master.db", ".\\1")
	shutil.copy(strCurDir + "\\config\\dictionary.db", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_Applications.xml", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_Terminal.xml", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_Keys.xml", ".\\1")
	#shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_APPS_SCHEMESPECIFIC.XML", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Terminal.xml", ".\\1")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Keys.xml", ".\\1")	
	shutil.copy(strCurDir + "\\config\\serial_profile.xml", ".\\1")
	shutil.copy(strCurDir + "\\config\\certnew.pem", ".\\1")  	
	shutil.copy(strCurDir + "\\config\\config.$$$", ".\\1")
	
	strFile = strAppName + ".vsa"
	shutil.copy(strCurDir + "\\out\\" + strFile, ".\\F1")
	shutil.copy(strCurDir + "\\config\\default.scr", ".\\1")  	
	os.system("FileSignature.exe -C " + strTempDir + "\\1\\Certif.crt -F " + strTempDir + "\\F1\\" + strFile + " -L -SM")	
	shutil.move(strTempDir + "\\F1\\" + strFile + ".p7s", strTempDir + "\\1")
	
	strFile = strTempDir + "\\F15\\VoyNs.lib"
	shutil.copy(strSDKLibPath + "\\VoyNs.lib", ".\\F15")  	
	os.system("FileSignature.exe -C " + strTempDir + "\\1\\Certif.crt -F " + strFile + " -L -SM")	
	shutil.move(strFile + ".p7s", strTempDir + "\\15")
	
	fileObj.write("I:1/" + strAppName + ".zip" + "\n")
	fileObj.close()
	
	strFile = strTempDir + "\\" + strAppName + ".zip"
	os.system(strTarExePath + " a -tzip > nul " + strFile + " .\\*")
	shutil.move(strFile, strTempDir3)
	
	strFile = strOutputDir + "\\dl." + strAppName + ".zip"
	os.system(strTarExePath + " a -tzip > nul " + strFile + " " + strTempDir3 + "\\*")
	
	
# MAIN PROGRAM ################################################################################


# Check Arguments -----------------------------------------------------------------------------

if(not(len(sys.argv))==6):
	printUsageInfo()
	quit()

strAppName = sys.argv[1];	
strAppVersion = sys.argv[2];
strPlatform = sys.argv[3];
strPackType = sys.argv[4];
strDontBuild = sys.argv[5];

if(not(strPlatform=="EVO" or strPlatform=="VOS" or strPlatform=="VOS2")):
	print("ERROR: Invalid Plaform!")
	printUsageInfo()
	quit()
	
if(not(strPackType=="PACK1" or strPackType=="PACK2" or strPackType=="PACK3")):
	print("ERROR:  Invalid Pack Option!")
	printUsageInfo()
	quit()
if(not(strDontBuild=="true" or strDontBuild=="false")):
	print("ERROR:  Invalid DONTBUILD Option!")
	printUsageInfo()
	quit()

	
# Main body -----------------------------------------------------------------------------------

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
print("Compiler  : " + strCompilerPath)
print("Linker    : " + strLinkerPath)
print("-------------------------------------------------------------------------------")

print("> Setting enviroment vars...")
os.environ["APP_NAME"] = strAppName
os.environ["PLATFORM"] = strPlatform
os.environ["TOOLCHAIN_PATH"] = strToolChainPath
os.environ["SDK_PATH"] = strSDKPath
os.environ["SDK_LIB_PATH"] = strSDKLibPath
os.environ["SDK_INCLUDES"] = strSDKIncludes
os.environ["SDK_LIBS"] = r"-lsvc_mplayer" 
os.environ["SDK_INCLUDES_EXTRA"] = strSDKIncludesExtra
os.environ["EOS_SDK_PATH"] = strEOSSDKPath
os.environ["EOS_SDK_INCLUDES"] = strEOSSDKIncludes
os.environ["ADK_PATH"] = strADKPath
os.environ["COMPILER"] = strCompilerPath
os.environ["LINKER"] = strLinkerPath
os.environ["COPTIONS"] = strCompilerOptions
os.environ["LOPTIONS"] = strLinkerOptions
os.environ["VRXSDK"] = os.environ["CORVET_EVO_TOOLCHAIN_PATH"]					# Used by linker (EVO)
os.environ["CTLS_LIB_PATH"] = strCTLSLibPath

print("> Creating required folders...")
createFoldersStructure()

if(strDontBuild=="false"): 
	print("> Compiling/Linking...")

	if(strPlatform=="EVO"):
		result = os.system(os.environ["CORVET_GNU_PATH"]+r"\bin\\make.exe -j5 --file " + strAppName + ".evo.mk")
	else:
		print(os.environ["CORVET_GNU_PATH"]+r"\bin\\make.exe -j5 --file " + strAppNameTarget + ".mk")
                        
		result = os.system(os.environ["CORVET_GNU_PATH"]+r"\bin\\make.exe -j5 --file " + strAppNameTarget + ".mk")
		
	result >> 8
	if(result!=0):
		print("")
		print("> Compilation error.")
		sys.exit()
print("-------------------------------------------------------------------------------")	
print("End Time make:   " + datetime.now().strftime('%H:%M:%S'))

strTempDir = strOutputDir + "\\temp1"
strTempDir2 = strOutputDir + "\\temp2"
strTempDir3 = strOutputDir + "\\temp3"
strPkgName = "pkg." + strAppName  + ".tgz"
strBundleName = "usr1.bundle.dl." + strPkgName
print("strAppName : " + strAppName)
print("strBundleName : " + strBundleName)
print("strPlatform : " + strPlatform)
if(strPlatform=="VOS"):
	setVOSBaseFilesList()
	packVOSVOS2()
elif(strPlatform=="VOS2"):
	setVOS2BaseFilesList()
	packVOSVOS2()
	print("> Final strPlatform : " + strPlatform)
elif(strPlatform=="EVO"):
	setEVOBaseFilesList()
	packEVO()
	
print("-------------------------------------------------------------------------------")
print("End Time Package:   " + datetime.now().strftime('%H:%M:%S'))
os.chdir(strOutputDir)
shutil.rmtree(strTempDir,ignore_errors=True)	
shutil.rmtree(strTempDir2,ignore_errors=True)
shutil.rmtree(strTempDir3,ignore_errors=True)	
shutil.rmtree(strOutputDir + "\\crt",ignore_errors=True)


print("-------------------------------------------------------------------------------")
print("End Time:   " + datetime.now().strftime('%H:%M:%S'))
