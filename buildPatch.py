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

strCurDir = os.getcwd()
strOutputDir = ""
strOutputDir2= ""
strAppName=""
strAppNameTarget="RefApp"
strAppVersion=""
strPlatform=""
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
strSDKIncludes=""
strSDKIncludesExtra=""
strEOSIncludes=""
strCTLSLibPath=""
strResourcesFolder= strCurDir + "\\resources"
strTarFileName=""
strTerminal="MX925"
lstBundleFiles = []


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
	global strOutputDir2
	
	
	os.chdir(strCurDir)
	print("cwd: %s" % os.getcwd())

	if os.path.exists(".\\Patch"):
		shutil.rmtree(".\\Patch")
		time.sleep(1)
	
	os.makedirs(".\\Patch")
	os.chdir(".\\Patch")
	strOutputDir = os.getcwd()
	os.chdir(strOutputDir)
	os.makedirs(".\\Out")
	os.makedirs(".\\crt")
	#os.makedirs(".\\CONTROL")
	os.chdir(".\\Out")
	strOutputDir2 = os.getcwd()
	os.chdir(strCurDir)
	print("cwd: %s" % os.getcwd())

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

#----------------------------------------------------------------------------------------------
		
def setVOSBaseFilesList():
	global strADKPath
	global strOutputDir
	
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
	print("    PLATFORM : VOS / VOS2")
	print("    PACKTYPE : PACK1 (OS+ADK+APP")
	print("               PACK2 (ADK+APP")
	print("               PACK3 (APP)")
	print("    DONTBUILD: true/false")

#----------------------------------------------------------------------------------------------
	
def packVOSVOS2():

	print("> Packing base software...")
						
	print("-------------------------------------------------------------------------------")	
	print("> Packing Application...")

	#Create outer CONTROL info --------------------------------

	print("cwd: %s" % os.getcwd())
	os.chdir(strOutputDir)
	print("cwd: %s" % os.getcwd())
#	os.chdir(".\\CONTROL")

	if os.path.exists(".\\CONTROL"):
		shutil.rmtree(".\\CONTROL")
	os.makedirs(".\\CONTROL")
	os.chdir(".\\CONTROL")

	fileObj = open("control", "w")
	fileObj.write("Package: " + "refapp" + "\n")
	fileObj.write("User: usr1\n")
	fileObj.write("Version: " + "1.0.0"+ "\n")
	fileObj.write("Category: patch\n")
	fileObj.close()

	#Create fonts package --------------------------------------

	#Create resources package ----------------------------------

	#Database --------------------------------------------------

	#VSS package -----------------------------------------------
	
	#App's binaries --------------------------------------------


	fileObj = open("start", "w")
	fileObj.write(strAppName + "\n")
	fileObj.close()

	os.chdir("..")

#	shutil.copy(strCurDir + "\\config\\scapp.cfg", ".")
#	shutil.copy(strCurDir + "\\config\\01.cfg", ".")
#	shutil.copy(strCurDir + "\\config\\scapp.cfg", ".")
#	shutil.copy(strCurDir + "\\out\\" + strAppName, ".")
	
	f=open(strCurDir + "\\config\\version.txt","w")
	f.write(strAppVersion)
	f.close()
	
	os.makedirs(".\\flash")
	#shutil.copy(strCurDir + "\\config\\master.db", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\dictionary.db", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\ctls.wav", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\EMV_Applications.xml", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Apps_SchemeSpecific.xml", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\EMV_Terminal.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_Keys.xml", ".\\flash")
	#shutil.copy(strCurDir + "\\config\\EMV_CTLS_Applications.xml", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Terminal.xml", ".\\flash")
	shutil.copy(strCurDir + "\\config\\EMV_CTLS_Keys.xml", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\serial_profile.xml", ".\\flash")
#--	shutil.copy(strCurDir + "\\config\\certnew.pem", ".\\flash")  
	os.makedirs(".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider2\\1.png", ".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider2\\2.png", ".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider2\\3.png", ".\\flash\\Slider")
	shutil.copy(strCurDir + "\\config\\Slider2\\idle.gif", ".\\flash\\Slider")
	
	#Final touches ---------------------------------------------

	os.chdir(strOutputDir)
	strTarFileName = "usr1.bundle.dl." + strAppName + ".tgz"
	strTarFileNameP7S = strTarFileName + ".p7s"	
	print(strTarExePath + " -czf " + strTarFileName + " * --force-local --exclude=" + strTarFileName + " --mode=755")
	#os.system(strTarExePath + " -czf " + strTarFileName + " * --force-local --exclude=" + strTarFileName + " --mode=755")	
	os.system("C:\\PROGRA~1\\7-Zip\\7z.exe" + " a -ttar -so " + "usr1.bundle.dl." + strAppName +".tar | C:\\PROGRA~1\\7-Zip\\7z.exe a -si -tgzip " + strTarFileName )
	os.system("FileSignature.exe -C " + strOutputDir + "\\crt\\Certif.crt -F " + strOutputDir + "\\" + strTarFileName + " -SM")	
	shutil.move(strOutputDir + "\\" + strTarFileName, strOutputDir2)
	shutil.move(strOutputDir + "\\" + strTarFileNameP7S, strOutputDir2)	
	#os.system("C:\\PROGRA~1\\7-Zip\\7z.exe x " +  strTarFileName + " -so | C:\\PROGRA~1\\7-Zip\\7z.exe x -aoa -si -ttar -o.")
	os.system("C:\\PROGRA~1\\7-Zip\\7z.exe x " +  strOutputDir2 + " -so | C:\\PROGRA~1\\7-Zip\\7z.exe x -aoa -si -ttar -o.")

	x = datetime.now()

#	strTarFileName = strAppName + "_" + str(x.year) + str(x.month) + str(x.day) + "_" + strAppVersion + ".tar"
#	os.system(strTarExePath + " -cf " + strTarFileName + " * --force-local --exclude=" + strTarFileName + " --mode=755")			

#	shutil.move(strTarFileName, strOutputDir)
	
	
#----------------------------------------------------------------------------------------------
	
	
# MAIN PROGRAM ################################################################################


# Check Arguments -----------------------------------------------------------------------------

if(not(len(sys.argv))==4):
	printUsageInfo()
	quit()

strAppName = sys.argv[1];	
strAppVersion = sys.argv[2];
strPlatform = sys.argv[3];

if(not(strPlatform=="VOS" or strPlatform=="VOS2")):
	print("ERROR: Invalid Plaform!")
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

setVOSConfig()
	
print("ToolChain : " + strToolChainPath)
print("SDK       : " + strSDKPath)
print("ADK       : " + strADKPath)
#print("Compiler  : " + strCompilerPath)
#print("Linker    : " + strLinkerPath)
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

print("-------------------------------------------------------------------------------")	

strPkgName = "pkg." + strAppName  + ".tgz"
strBundleName = "usr1.bundle.dl." + strPkgName

#setVOSBaseFilesList()
packVOSVOS2()
	


print("-------------------------------------------------------------------------------")
print("End Time:   " + datetime.now().strftime('%H:%M:%S'))
