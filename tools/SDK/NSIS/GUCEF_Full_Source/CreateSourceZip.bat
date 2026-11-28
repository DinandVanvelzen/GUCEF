
:: *** Get rid of an existing package ***

del GUCEF_FULL_SOURCE.zip

:: *** Set some environment variables ***

SET ZIPOUTPUTDIR=%CD%
cd..
cd..
cd..
cd InfoZip
cd MSWIN
cd WIN32
SET ZIPTOOLDIR=%CD%
cd..
cd..
cd..
cd..
SET ARCHIVEROOTDIR=%CD%

:: *** Get rid of data we dont need in the GUCEF dirs ***

:: - Disabled in favor of a removal after zip creation
::   it is a better idea to mess with the zip then with the archive ;)

:: *** Create the zip file using the GUCEF archive + dependencies ***

%ZIPTOOLDIR%\zip.exe -v -r %ZIPOUTPUTDIR%\GUCEF_FULL_SOURCE.zip %ARCHIVEROOTDIR% -x@%ZIPOUTPUTDIR%\ExcludeFromZip.txt

:: *** Get rid of data we dont need in the zip GUCEF dirs ***


REM *** FINISHED!!! ***