@echo off
cls

set STARTTIME=%TIME%
set APP_NAME=refapp
set APP_VERSION=1.0.0
set VOS_USER=usr1

set TOOLCHAIN_PATH=""
set SDK_PATH=""
set ADK_PATH=""
set COMPILER=""
set COPTIONS=""
set DEBUG=""
set CLEAN=0
set PACK=0
set BUNDLE_PATH=""

set HOME_PATH=%cd%
set CORE_LIB_PATH=C:\desarrollo\corvet\out

if "%TOOLS_PATH%" == "" SET TOOLS_PATH=%HOME_PATH%\tools

if not "%2" == "DEBUG" if not "%" == "RELEASE" (
  echo CONFIGURACION INVALIDA
  goto EXIT
)

if "%3"=="CLEAN" set CLEAN=1
if "%4"=="CLEAN" set CLEAN=1

if "%3"=="PACK" set PACK=1
if "%4"=="PACK" set PACK=1

if "%3"=="PACKFULL" set PACK=2
if "%4"=="PACKFULL" set PACK=2

if "%1" == "VRXEVO" (
  set PLATFORM=VRXEVO
  goto VRXEVO_BLOCK
) else if "%1" == "VOS" (
  set PLATFORM=VOS
  goto VOS_BLOCK
) else if "%1" == "VOS2" (
  set PLATFORM=VOS2
  goto VOS2_BLOCK
) else (
  echo PLATAFORMA INVALIDA
  goto EXIT
)



:VRXEVO_BLOCK
  set TOOLCHAIN_PATH=C:\vde\toolchains\windows\vrx
  set SDK_PATH=C:\vde\SDKs\vrx\VRX_3_8_5
  set ADK_PATH=C:\vde\ADKs\adk-full-4.3.1-264\vrx
  goto CLEAN
    
:VOS_BLOCK
  set TOOLCHAIN_PATH=C:\vde\toolchains\windows\vos
  set SDK_PATH=C:\vde\toolchains\Mx9xxSDK-1.2.7-DTK400.410200
  set SDK_LIB_PATH=%SDK_PATH%\usr\local\lib
  rem set ADK_PATH=C:\vde\toolchains\adk-full-4.3.1-264\vos
  set ADK_PATH=C:\vde\toolchains\adk-full-4.3.1-264\vos2
  set ADK_LIB_PATH=%ADK_PATH%\lib
  set BUNDLE_PATH=%HOME_PATH%\bundle\vos
  set CYGWIN=nodosfilewarning
  set COMPILER=%TOOLCHAIN_PATH%\arm-verifone-linux-gnueabi\bin\arm-verifone-linux-gnueabi-g++.exe
  set LINKER=%TOOLCHAIN_PATH%\arm-verifone-linux-gnueabi\bin\arm-verifone-linux-gnueabi-g++.exe
  if "%2" == "DEBUG" set DEBUG=-D__VOS_DEBUG
  set COPTIONS=-c -Wno-write-strings %DEBUG% -D__arm -pthread
  set LOPTIONS=--sysroot=%SDK_PATH% -Wl,-rpath=%SDK_PATH%\usr\local\lib\svcmgr -W1, -unresolved-symbols=ignore-in-shared-libs
  goto CLEAN
  
:VOS2_BLOCK
  set TOOLCHAIN_PATH=C:\vde\toolchains\windows\vos2
  rem set SDK_PATH=C:\vde\toolchains\vos2-sdk-winx86-release-30410200
  set SDK_PATH=C:\vde\toolchains\vos2-sdk-winx86-release-30410400
  set SDK_LIB_PATH=%SDK_PATH%\usr\local\lib
  rem set ADK_PATH=C:\vde\toolchains\adk-full-4.3.1-264\vos2
  set ADK_PATH=C:\vde\toolchains\adk-full-4.3.1-264\vos2
  set ADK_LIB_PATH=%ADK_PATH%\lib
  set BUNDLE_PATH=%HOME_PATH%\bundle\vos2
  set CYGWIN=nodosfilewarning
  set COMPILER=%TOOLCHAIN_PATH%\gcc-linaro-arm-linux-gnueabihf-4.7-2013.03\bin\arm-linux-gnueabihf-g++.exe
  set LINKER=%TOOLCHAIN_PATH%\gcc-linaro-arm-linux-gnueabihf-4.7-2013.03\bin\arm-linux-gnueabihf-g++.exe
  if "%2" == "DEBUG" set DEBUG=-D__VOS_DEBUG
  set COPTIONS=-c -Wno-write-strings %DEBUG% -D__arm -pthread
  rem set LOPTIONS=-rpath=%SDK_PATH%\lib -W1,-rpath=$(SDK_PATH)\usr\lib -Wl,-rpath=%SDK_PATH%\usr\local\lib\svcmgr -W1,-rpath=%SDK_PATH%\usr\local\lib -W1,-rpath=%SDK_PATH%\usr\lib -W1,-unresolved-symbols=ignore-in-shared-libs						
  set LOPTIONS=-Wl,-rpath=$(SDK_PATH)\usr\lib -Wl,-rpath=$(SDK_PATH)\usr\local\lib -Wl,-rpath=$(SDK_PATH)\lib -Wl,-rpath=$(SDK_PATH)\usr\local\lib\svcmgr
  goto CLEAN                
  

:CLEAN
  if %CLEAN%==0 goto BUILD
  @echo:
  @echo ##############################################################################
  @echo # CLEANING...
  @del /Q .\obj\*.*
  @del /Q .\out\*.*
  @if exist src\pre.h.gch del /q src\pre.h.gch
  goto BUILD

:BUILD
  @echo:
  @echo ##############################################################################
  @echo # BUILDING %PLATFORM% / %2
  cd %HOME_PATH%
  if not exist obj mkdir obj
  if not exist out mkdir out   
  call "C:\Program Files (x86)\GnuWin32\bin\make.exe" -j5 --file %APP_NAME%.mk
  if %errorlevel% neq 0 goto EXIT
  if "%PLATFORM%"=="VRXEVO" goto VRXEVO_PACK
  if "%PLATFORM%"=="VOS" goto VOS_PACK
  if "%PLATFORM%"=="VOS2" goto VOS_PACK 

:VRXEVO_PACK
  if %PACK%==0 goto EXIT
  @echo:
  @echo ##############################################################################
  @echo # PACKING...
  goto EXIT
    
:VOS_PACK
  if %PACK%==0 goto EXIT
  @echo:
  @echo ##############################################################################
  @echo # PACKING...
  @echo # Creating folders structure...
  if exist bundle (
    del /s /q bundle\*.* > nul
    rmdir /s /q bundle
    @rem esperar un segundo despues del delete a que se liberen los handles sobre bundle y subdirs
    ping 127.0.0.1 -n 2 -w 1000 > nul
    if exist bundle (
      echo Unable to delete BUNDLE folder
      goto EXIT
    )
  )
  call:MakeDirectoryWithExitOnFail %HOME_PATH%\bundle
  call:MakeDirectoryWithExitOnFail %BUNDLE_PATH%
  call:MakeDirectoryWithExitOnFail %BUNDLE_PATH%\CONTROL
  call:MakeDirectoryWithExitOnFail %BUNDLE_PATH%\flash
  call:MakeDirectoryWithExitOnFail %BUNDLE_PATH%\lib
  call:MakeDirectoryWithExitOnFail %BUNDLE_PATH%\www
  call:MakeDirectoryWithExitOnFail %HOME_PATH%\resources\CONTROL

  rem APPLICATION TAR ----------------------------------------------------------------
  @echo # Creating APPLICATION TAR file...
  cd %BUNDLE_PATH%    
  @echo Package: %APP_NAME% > CONTROL\control
  @echo User: %VOS_USER% >> CONTROL\control
  @echo Version: %APP_VERSION% >> CONTROL\control
  @echo Group: system >> CONTROL\control
  @echo %APP_NAME% > CONTROL\start
  
  @copy %HOME_PATH%\config\scapp.cfg > nul
  @copy %HOME_PATH%\config\01.cfg > nul
  
  cd %BUNDLE_PATH%\flash
  @copy %HOME_PATH%\config\master.db > nul
  @copy %HOME_PATH%\config\dictionary.db > nul
  @copy %HOME_PATH%\config\*.xml > nul
  @copy %HOME_PATH%\config\*.pem > nul
  
  cd %BUNDLE_PATH%\lib
  copy %SDK_PATH%\usr\local\lib\svcmgr\libsvc_logmgr.so > nul
  copy %SDK_PATH%\usr\local\lib\svcmgr\libsvc_usbg.so > nul
  copy %SDK_PATH%\usr\local\lib\svcmgr\libsvc_sound.so > nul
  copy %SDK_PATH%\usr\lib\libasound.so > nul
  rem copy %SDK_PATH%\usr\local\lib\libvfimsr.so > nul
  
  copy %SDK_PATH%\usr\local\lib\liblogapi.so > nul
  copy %SDK_PATH%\usr\local\lib\libvfisec.so >  nul
  copy %SDK_PATH%\usr\local\lib\svcmgr\libsvc_security.so >  nul
  rem copy %SDK_PATH%\usr\local\lib\svcmgr\libsvc_led.so >  nul

  cd %BUNDLE_PATH%
  @copy %HOME_PATH%\config\%APP_NAME%_log.conf %BUNDLE_PATH% > nul
  @copy %HOME_PATH%\config\scapp_log.conf %BUNDLE_PATH% > nul
  @copy %HOME_PATH%\config\scapp.conf %BUNDLE_PATH% > nul
  @copy %HOME_PATH%\out\%APP_NAME% %BUNDLE_PATH%\%APP_NAME% > nul
 
  @echo # Packing and Signing...
  cd %BUNDLE_PATH%
  C:\cygwin\bin\tar.exe -cf pkg.%APP_NAME%.tar * --mode=755       
  call:MakeDirectoryWithExitOnFail %BUNDLE_PATH%\crt
  FileSignature.exe -C %HOME_PATH%\crt\Certif.crt -F %BUNDLE_PATH%\pkg.%APP_NAME%.tar -SM  

  rem Outer CONTROL file -------------------------------------------------------------
  cd %BUNDLE_PATH%
  rmdir /s /q "CONTROL"
  mkdir CONTROL
  @echo Package: %APP_NAME% > CONTROL\control
  @echo User: %VOS_USER% >> CONTROL\control
  @echo Version: %APP_VERSION% >> CONTROL\control
  @echo removeresources >> CONTROL\remove
  @echo removefonts >> CONTROL\remove
  
  rem CRT folder ---------------------------------------------------------------------
  cd %BUNDLE_PATH%
  xcopy %HOME_PATH%\crt crt > nul 
  
  rem RESOURCES TAR FILE -------------------------------------------------------------
  if %PACK%==2 (
    @echo # Creating RESOURCES TAR file...
    cd %HOME_PATH%\resources\www
    C:\cygwin\bin\tar.exe -cf pkg.dl.resources.tar * --mode=755        
    move pkg.dl.resources.tar %BUNDLE_PATH%> nul
    FileSignature.exe -C %HOME_PATH%\crt\Certif.crt -F %BUNDLE_PATH%\pkg.dl.resources.tar -SM

    @echo # Creating FONTS TAR file...
    cd %HOME_PATH%\resources\fonts
    if exist CONTROL\control del /q CONTROL\control > nul
    @echo Package: fonts > CONTROL\control
    @echo Group: share >> CONTROL\control
    @echo User: %VOS_USER% >> CONTROL\control
    @echo Version: 1.0.0 >> CONTROL\control
    @echo Type: userfont >> CONTROL\control
    C:\cygwin\bin\tar.exe -cf pkg.dl.fonts.tar * --mode=755 
    move pkg.dl.fonts.tar %BUNDLE_PATH%> nul
    FileSignature.exe -C %HOME_PATH%\crt\Certif.crt -F %BUNDLE_PATH%\pkg.dl.fonts.tar -SM
  ) 

  rem VSS FILES ----------------------------------------------------------------------

  rem TG7 FILE -----------------------------------------------------------------------
  cd %BUNDLE_PATH%
  @echo # Creating TG7 file...
  if %PACK%==2 (
      C:\cygwin\bin\tar.exe -czf usr1.bundle.dl.%APP_NAME%.tgz pkg.%APP_NAME%.tar pkg.%APP_NAME%.tar.p7s CONTROL crt pkg.dl.resources.tar pkg.dl.resources.tar.p7s pkg.dl.fonts.tar pkg.dl.fonts.tar.p7s --mode=755 
  ) else (
    C:\cygwin\bin\tar.exe -czf usr1.bundle.dl.%APP_NAME%.tgz pkg.%APP_NAME%.tar pkg.%APP_NAME%.tar.p7s CONTROL crt 
  )
  FileSignature.exe -C %HOME_PATH%\crt\Certif.crt -F %BUNDLE_PATH%\usr1.bundle.dl.%APP_NAME%.tgz -SM
  
  rem FINAL TAR FILE -----------------------------------------------------------------
  @echo # Creating FINAL TAR file...
  C:\cygwin\bin\tar.exe -cf dl.%APP_NAME%.tar usr1.bundle.dl.%APP_NAME%.tgz usr1.bundle.dl.%APP_NAME%.tgz.p7s --mode=755 
  
  rem Deleting temporary files -------------------------------------------------------
  @echo # Deleting temporary files...
  rmdir /s /q "CONTROL"
  rmdir /s /q "lib"
  rmdir /s /q "www"
  del pkg*.*
  del usr1*.*
  del %APP_NAME%_log.conf
  del %APP_NAME%
  cd %HOME_PATH%
  
  @echo:        
  goto EXIT
    
:MakeDirectoryWithExitOnFail
  if exist %~1 goto:eof
  mkdir %~1
  if errorlevel 1 (
    echo Error mkdir %~1 Aborting.
    goto EXIT
  )
  goto:eof

:EXIT
	@echo:
  @echo ##############################################################################
  if %errorlevel% neq 0 (
    @echo # STATUS: ERROR!
  ) else (
    @echo # STATUS:  OK
  )
  @echo # INICIO: %STARTTIME%
  @echo # FIN   : %TIME%
  @echo:
