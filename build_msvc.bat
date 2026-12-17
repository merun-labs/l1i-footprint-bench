@echo off
cl /nologo /O2 /std:c17 /W4 /WX l1i_footprint_bench.c /Fe:l1i_footprint_bench.exe /link /OPT:NOICF
if errorlevel 1 exit /b 1
l1i_footprint_bench.exe
