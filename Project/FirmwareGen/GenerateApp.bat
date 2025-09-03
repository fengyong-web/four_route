@setlocal enabledelayedexpansion 
@echo off
echo Generate By:
echo *********************************
echo               GHED
echo *********************************
echo ---------------------------------
echo Add CRC32 At The End Of Binary
echo ---------------------------------
set WorkPath=%~dp0
rem echo "%~dp0"
rem echo "%~dpnx1"
rem echo "%~dp1"
rem echo "%~nx1"
rem echo "%~n1"
set SREC_PATH=%WorkPath%bin\
del %WorkPath%application\*.bin 
del %WorkPath%out\*.bin 
copy %~dpnx1 %~dp1..\FirmwareGen\application\%~nx1
for %%i in (%WorkPath%application\*.bin) do ( 
    set Length=%%~zi 
    set Name=%%i
    set Name=!Name:%WorkPath%application\=! 
    echo File Name: !Name! 
    echo File Size: !Length! Bytes
    %SREC_PATH%srec_cat.exe -generate 0x00000280 0x00000284 -constant-l-e !Length! 4 %%i -binary -exclude 0x00000280 0x00000284 -o %%i -binary
    %SREC_PATH%srec_cat.exe %%i -binary -crc32-l-e !Length! -o %WorkPath%out\!Name! -binary 
)
SET YY=%DATE:~2,2%
SET MM=%DATE:~5,2%
SET DD=%DATE:~8,2%
rem SET /p ver=version:
copy %WorkPath%out\!Name! %WorkPath%out\%~n1_d2_hdscf460_%YY%%MM%%DD%.bin
del %WorkPath%out\!Name! 
rem pause
rem exit