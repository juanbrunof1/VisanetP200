echo off

set CORVET_GNU_PATH=C:\GnuWin32
set CORVET_TOOLS_PATH=C:\vde\toolchains\tools

set CORVET_EVO_TOOLCHAIN_PATH=C:\vde\toolchains\vvsdk395
set CORVET_EVO_SDK_PATH=C:\vde\toolchains\vvsdk395
set CORVET_EVO_ADK_PATH=C:\vde\toolchains\adk-full-4.3.4-369\vrx
set CORVET_EVO_COMPILER_PATH=%CORVET_EVO_TOOLCHAIN_PATH%\bin\vrxcc.exe
set CORVET_EVO_LINKER_PATH=%CORVET_EVO_TOOLCHAIN_PATH%\bin\vrxcc.exe
set CORVET_EVO_TAR_PATH=C:\cygwin\bin\tar.exe
set CORVET_EVO_EOS_SDK_PATH=C:\vde\toolchains\EOSSDK011-02080700
set CORVET_EVO_EOS_PATH=C:\vde\toolchains\os\evo\EOS011-02081001\Vx011-EOS.zip
set CORVET_EVO_CTLS_PATH=%CORVET_EVO_ADK_PATH%\lib
set CORVET_EVO_OS_PATH=C:\vde\toolchains\os\evo\WT000500-20170320.zip
set CORVET_EVO_EOS_PATH=C:\vde\toolchains\EOSSDK011-02080100
set CORVET_EVO_COMPILER_PATH=%CORVET_EVO_TOOLCHAIN_PATH%\bin\vrxcc.exe
set CORVET_EVO_LINKER_PATH=%CORVET_EVO_TOOLCHAIN_PATH%\bin\vrxcc.exe

set CORVET_VOS_TOOLCHAIN_PATH=C:\vde\toolchains\windows\vos
set CORVET_VOS_SDK_PATH=C:\VDE\sdks\vos\Mx9xxSDK-1.2.7-DTK400.812500
set CORVET_VOS_ADK_PATH=C:\vde\adks\adk-full-4.4.21-676\vos
REM set CORVET_VOS_ADK_PATH=C:\VDE\toolchains\adk-full-4.4.8-305\vos
set CORVET_VOS_COMPILER_PATH=%CORVET_VOS_TOOLCHAIN_PATH%\arm-verifone-linux-gnueabi\bin\arm-verifone-linux-gnueabi-g++.exe
set CORVET_VOS_LINKER_PATH=%CORVET_VOS_TOOLCHAIN_PATH%\arm-verifone-linux-gnueabi\bin\arm-verifone-linux-gnueabi-ar.exe
set CORVET_VOS_TAR_PATH=C:\cygwin\bin\tar.exe
REM set CORVET_VOS_OS_PATH=C:\vde\toolchains\os\mx\dl.MX-release-30811200-prod.tgz
REM set CORVET_VOS_OS_PATH=C:\vde\toolchains\os\mx\dl.MX-release-30811300-prod.tgz
set CORVET_VOS_OS_PATH=C:\VDE\adks\adk-full-4.4.21-676\vos\load\os\dl.MX-release-30812500-prod.tgz


set CORVET_VOS2_TOOLCHAIN_PATH=C:\vde\toolchains\windows\vos2
rem set CORVET_VOS2_SDK_PATH=C:\vde\toolchains\vos2-sdk-winx86-release-30810500\vos2
rem set CORVET_VOS2_SDK_PATH=C:\VDE\SDKs\vos2\vos2-sdk-winx86-release-30811100\vos2
rem set CORVET_VOS2_SDK_PATH=C:\VDE\SDKs\adk-sdk-vos2-4.7.12-RC3-1101\vos2
rem set CORVET_VOS2_ADK_PATH=C:\VDE\ADKs\adk-full-4.7.12-RC3-1101\vos2
set CORVET_VOS2_SDK_PATH=C:\VDE\SDKs\vos2\adk-sdk-vos2-4.7.5-879\vos2
set CORVET_VOS2_ADK_PATH=C:\VDE\ADKs\vos2\adk-full-4.7.5-879\vos2
set CORVET_VOS2_COMPILER_PATH=%CORVET_VOS2_TOOLCHAIN_PATH%\gcc-linaro-arm-linux-gnueabihf-4.7-2013.03\bin\arm-linux-gnueabihf-g++.exe
set CORVET_VOS2_LINKER_PATH=%CORVET_VOS2_TOOLCHAIN_PATH%\gcc-linaro-arm-linux-gnueabihf-4.7-2013.03\bin\arm-linux-gnueabihf-ar.exe
set CORVET_VOS2_TAR_PATH=C:\cygwin64\bin\tar.exe
set CORVET_VOS2_OS_PATH=C:\VDE\toolchains\os\VOS2\vos2_load_solutions_dl.adk-4.7.5-879-vos2-engage-prod.tgz

