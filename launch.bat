cls
rem call build.bat VOS2 DEBUG CLEAN PACK
call build.py.bat visanet 1.0.0 VOS PACK2 false
C:\Progra~1\VERIFONE\Mx800Downloader\Mx800Downloader.exe -n C:\Apps\adc-lac-corebasedapps-visanet-mx\bundle\VOS\*.tar -send -reboot